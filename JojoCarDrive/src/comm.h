
/**
 *
 * 实现 esp 1v1 通信
 * 上电后自动配对
 *
 */

#ifndef __COMM_H__
#define __COMM_H__

#include <stdint.h>

enum message_type_t
{
    UNKNOWN = 0,      // 未知
    PAIRING_REQUEST,  // 配对请求
    PAIRING_RESPONSE, // 配对响应
    BIZ_MESSAGE,      // 业务消息
};

typedef struct message_playload_t
{
    uint8_t type;    // 消息类型
    uint8_t content; // 消息内容
} message_playload_t;

// 业务消息接收回调
typedef void (*recv_biz_msg_cb_t)(uint8_t content);

// 初始化通信
void communication_init();

// 是否配对成功
bool communication_is_paired();

// 配对
bool communication_paring();

// 注册业务消息接收回调
void communication_register_recv_biz_msg_cb(recv_biz_msg_cb_t cb);

// 发送业务消息
void communication_send_biz_msg(uint8_t content);

#endif