#include "ctrl.h"
#include <OneButton.h>
#include "comm.h"

OneButton forward_button(D1);                // 前进
OneButton backward_button(D2);               // 后退
OneButton left_button(D5);                   // 左转
OneButton right_button(D6);                  // 右转
OneButton speedup_button(D7);                // 加速
OneButton speeddown_button(D3, true, false); // 减速 D3默认已上拉
OneButton stop_button(D8, false, false);     // 停止

void ctrl_init()
{
    forward_button.attachClick([]
                               {
                                Serial.println("forward");
                                communication_send_biz_msg(ctrl_state_t::CTRL_STATE_FORWARD); });

    backward_button.attachClick([]
                                {
                                    Serial.println("backward");
                                communication_send_biz_msg(ctrl_state_t::CTRL_STATE_BACKWARD); });

    left_button.attachClick([]
                            {
                                Serial.println("left");
                            communication_send_biz_msg(ctrl_state_t::CTRL_STATE_LEFT); });

    right_button.attachClick([]
                             {
                                Serial.println("right");
                             communication_send_biz_msg(ctrl_state_t::CTRL_STATE_RIGHT); });

    speedup_button.attachClick([]
                               {
                                Serial.println("speedup");
                                communication_send_biz_msg(ctrl_state_t::CTRL_STATE_SPEEDUP); });

    speeddown_button.attachClick([]
                                 {
                                    Serial.println("speeddown");
                                    communication_send_biz_msg(ctrl_state_t::CTRL_STATE_SPEEDDOWN); });

    stop_button.attachClick([]
                            {
                                Serial.println("stop");
                                communication_send_biz_msg(ctrl_state_t::CTRL_STATE_STOP); });
}

void ctrl_loop()
{
    forward_button.tick();
    backward_button.tick();
    left_button.tick();
    right_button.tick();
    speedup_button.tick();
    speeddown_button.tick();
    stop_button.tick();
}