/**
 *
 * 按键控制
 *
 */

#ifndef __CTRL_H__
#define __CTRL_H__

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

    void ctrl_init();
    void ctrl_loop();

#ifdef __cplusplus
}
#endif
#endif