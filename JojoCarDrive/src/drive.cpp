#include "drive.h"
#include <Arduino.h>

const uint8_t AIN1 = D1;
const uint8_t AIN2 = D2;
const uint8_t BIN1 = D3;
const uint8_t BIN2 = D4;
const uint8_t AIN1_1 = D5;
const uint8_t AIN2_1 = D6;
const uint8_t BIN1_1 = D7;
const uint8_t BIN2_1 = D8;

const int MAX_SPEED = 100;
const int MIN_SPEED = 0;
int current_speed = 50;

void drive_init()
{
    pinMode(AIN1, OUTPUT);
    pinMode(AIN2, OUTPUT);
    pinMode(BIN1, OUTPUT);
    pinMode(BIN2, OUTPUT);
    pinMode(AIN1_1, OUTPUT);
    pinMode(AIN2_1, OUTPUT);
    pinMode(BIN1_1, OUTPUT);
    pinMode(BIN2_1, OUTPUT);
}

void set_speed(int speed)
{
    if (speed > MAX_SPEED)
    {
        current_speed = MAX_SPEED;
    }
    else if (speed < MIN_SPEED)
    {
        current_speed = MIN_SPEED;
    }
    else
    {
        current_speed = speed;
    }
}

int speed_to_pwm_val()
{
    return map(current_speed, MIN_SPEED, MAX_SPEED, 0, 255);
}

void drive_car_by_state(uint8_t state)
{
    switch (state)
    {
    case ctrl_state_t::CTRL_STATE_FORWARD: // 前进
        digitalWrite(AIN1, LOW);
        analogWrite(AIN2, speed_to_pwm_val());
        analogWrite(BIN1, speed_to_pwm_val());
        digitalWrite(BIN2, LOW);
        analogWrite(AIN1_1, speed_to_pwm_val());
        digitalWrite(AIN2_1, LOW);
        digitalWrite(BIN1_1, LOW);
        analogWrite(BIN2_1, speed_to_pwm_val());
        break;
    case ctrl_state_t::CTRL_STATE_BACKWARD: // 后退
        analogWrite(AIN1, speed_to_pwm_val());
        digitalWrite(AIN2, LOW);
        digitalWrite(BIN1, LOW);
        analogWrite(BIN2, speed_to_pwm_val());
        digitalWrite(AIN1_1, LOW);
        analogWrite(AIN2_1, speed_to_pwm_val());
        analogWrite(BIN1_1, speed_to_pwm_val());
        digitalWrite(BIN2_1, LOW);
        break;
    case ctrl_state_t::CTRL_STATE_LEFT: // 左转
        analogWrite(AIN1, speed_to_pwm_val());
        digitalWrite(AIN2, LOW);
        analogWrite(BIN1, speed_to_pwm_val());
        digitalWrite(BIN2, LOW);
        analogWrite(AIN1_1, speed_to_pwm_val());
        digitalWrite(AIN2_1, LOW);
        analogWrite(BIN1_1, speed_to_pwm_val());
        digitalWrite(BIN2_1, LOW);
        break;
    case ctrl_state_t::CTRL_STATE_RIGHT: // 右转
        digitalWrite(AIN1, LOW);
        analogWrite(AIN2, speed_to_pwm_val());
        digitalWrite(BIN1, LOW);
        analogWrite(BIN2, speed_to_pwm_val());
        digitalWrite(AIN1_1, LOW);
        analogWrite(AIN2_1, speed_to_pwm_val());
        digitalWrite(BIN1_1, LOW);
        analogWrite(BIN2_1, speed_to_pwm_val());
        break;
    case ctrl_state_t::CTRL_STATE_SPEEDUP: // 加速
        set_speed(current_speed + 10);
        break;
    case ctrl_state_t::CTRL_STATE_SPEEDDOWN: // 减速
        set_speed(current_speed - 10);
        break;
    case ctrl_state_t::CTRL_STATE_STOP: // 停止
        digitalWrite(AIN1, HIGH);
        digitalWrite(AIN2, HIGH);
        digitalWrite(BIN1, HIGH);
        digitalWrite(BIN2, HIGH);
        digitalWrite(AIN1_1, HIGH);
        digitalWrite(AIN2_1, HIGH);
        digitalWrite(BIN1_1, HIGH);
        digitalWrite(BIN2_1, HIGH);
        break;
    }
}
