/**
 *
 * 小车驱动
 *
 */

#ifndef __DRIVE_H__
#define __DRIVE_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

    enum ctrl_state_t
    {
        CTRL_STATE_FORWARD = 1, // 前进
        CTRL_STATE_BACKWARD,    // 后退
        CTRL_STATE_LEFT,        // 左转
        CTRL_STATE_RIGHT,       // 右转
        CTRL_STATE_SPEEDUP,     // 加速
        CTRL_STATE_SPEEDDOWN,   // 减速
        CTRL_STATE_STOP,        // 停止
    };

    void drive_init();

    void drive_car_by_state(uint8_t state);

#ifdef __cplusplus
}
#endif
#endif