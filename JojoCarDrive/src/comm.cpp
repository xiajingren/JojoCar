#include "comm.h"
#include <ESP8266WiFi.h>
#include <espnow.h>

// 广播地址
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// 配对标志
bool isPaired = false;
// 对方设备的 MAC 地址
uint8_t peerAddress[6] = {0};

// 接受业务消息的回调
static recv_biz_msg_cb user_recv_biz_msg_cb = NULL;

void on_data_recv(uint8_t *mac_addr, uint8_t *data, uint8_t len)
{
    message_playload *msg = (message_playload *)data;

    Serial.print("Received Message !  ");
    Serial.print("type=");
    Serial.println(msg->type);
    Serial.print(", content=");
    Serial.println(msg->content);

    if (msg->type == message_type::PAIRING_REQUEST) // 配网请求
    {
        if (isPaired)
            return;

        message_playload resp;
        resp.type = message_type::PAIRING_RESPONSE;

        esp_now_add_peer(mac_addr, ESP_NOW_ROLE_COMBO, 1, NULL, 0); // 添加对端设备  广播的时候可以不指定，单点的需要指定
        esp_now_send(mac_addr, (uint8_t *)&resp, sizeof(resp));     // 响应配网请求
        Serial.print("Pairing request received !!! peerAddress: ");
    }
    else if (msg->type == message_type::PAIRING_RESPONSE) // 配网响应
    {
        if (isPaired)
            return;

        memcpy(peerAddress, mac_addr, 6);                              // 记录mac地址
        esp_now_add_peer(peerAddress, ESP_NOW_ROLE_COMBO, 1, NULL, 0); // 添加对端设备  广播的时候可以不指定，单点的需要指定
        isPaired = true;                                               // 配对成功
        Serial.print("Pairing successful !!! peerAddress: ");
    }
    else if (msg->type == message_type::BIZ_MESSAGE) // 业务消息
    {
        if (!isPaired)
            return;

        if (user_recv_biz_msg_cb)
            user_recv_biz_msg_cb(msg->content);
    }
}

void communication_init()
{
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    if (esp_now_init() != 0)
    {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

    esp_now_set_self_role(ESP_NOW_ROLE_COMBO);
    // 注册接收回调
    esp_now_register_recv_cb(on_data_recv);

    message_playload req;
    req.type = message_type::PAIRING_REQUEST;

    while (!isPaired)
    {
        esp_now_send(peerAddress, (uint8_t *)&req, sizeof(req)); // 发送请求配对消息
        delay(1000);
    }
}

bool communication_isPaired()
{
    return isPaired;
}

void communication_register_recv_biz_msg_cb(recv_biz_msg_cb cb)
{
    user_recv_biz_msg_cb = cb;
}

void communication_send_biz_msg(uint8_t content)
{
    if (!isPaired)
        return;

    message_playload msg;
    msg.type = message_type::BIZ_MESSAGE;

    esp_now_send(peerAddress, (uint8_t *)&msg, sizeof(msg)); // 发送业务消息
    Serial.print("send biz msg !!! content=");
    Serial.println(content);
}
