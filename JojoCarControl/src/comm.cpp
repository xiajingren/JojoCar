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
static recv_biz_msg_cb_t recv_biz_msg_cb = NULL;

String macToString(const uint8_t *mac)
{
    char macStr[18];
    snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return String(macStr);
}

void send_pairing_request()
{
    message_playload_t req;
    req.type = message_type_t::PAIRING_REQUEST;

    Serial.println("Send pairing request...");
    esp_now_send(broadcastAddress, (uint8_t *)&req, sizeof(req)); // 广播发送请求配对消息
}

void send_pairing_response(uint8_t *mac_addr)
{
    message_playload_t resp;
    resp.type = message_type_t::PAIRING_RESPONSE;

    esp_now_add_peer(mac_addr, ESP_NOW_ROLE_COMBO, 1, NULL, 0); // 添加对端设备  广播的时候可以不指定，单点的需要指定
    esp_now_send(mac_addr, (uint8_t *)&resp, sizeof(resp));     // 响应配网请求
    Serial.print("Send pairing response !!! mac_addr: ");
    Serial.println(macToString(mac_addr));
}

void on_data_recv(uint8_t *mac_addr, uint8_t *data, uint8_t len)
{
    message_playload_t *msg = (message_playload_t *)data;

    Serial.print("Received Message !  ");
    Serial.print("  mac=");
    Serial.println(macToString(mac_addr));
    Serial.print("  ,type=");
    Serial.print(msg->type);
    Serial.print("  ,content=");
    Serial.println(msg->content);

    if (msg->type == message_type_t::PAIRING_REQUEST) // 配网请求
    {
        if (isPaired)
            return;

        // 配对响应
        send_pairing_response(mac_addr);
    }
    else if (msg->type == message_type_t::PAIRING_RESPONSE) // 配网响应
    {
        if (isPaired)
            return;

        memcpy(peerAddress, mac_addr, 6);                              // 记录mac地址
        esp_now_add_peer(peerAddress, ESP_NOW_ROLE_COMBO, 1, NULL, 0); // 添加对端设备  广播的时候可以不指定，单点的需要指定
        isPaired = true;                                               // 配对成功
        Serial.print("Pairing successful !!! peerAddress: ");
        Serial.println(macToString(peerAddress));

        // 配对成功，也给对方发一次响应 让对方也配对成功
        send_pairing_response(mac_addr);
    }
    else if (msg->type == message_type_t::BIZ_MESSAGE) // 业务消息
    {
        if (!isPaired)
            return;

        if (recv_biz_msg_cb)
            recv_biz_msg_cb(msg->content);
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
}

bool communication_is_paired()
{
    return isPaired;
}

bool communication_paring()
{
    if (isPaired)
        return isPaired;

    send_pairing_request();
    return isPaired;
}

void communication_register_recv_biz_msg_cb(recv_biz_msg_cb_t cb)
{
    recv_biz_msg_cb = cb;
}

void communication_send_biz_msg(uint8_t content)
{
    if (!isPaired)
        return;

    message_playload_t msg;
    msg.type = message_type_t::BIZ_MESSAGE;
    msg.content = content;

    esp_now_send(peerAddress, (uint8_t *)&msg, sizeof(msg)); // 发送业务消息
    Serial.print("Send biz msg !!! content=");
    Serial.println(content);
}
