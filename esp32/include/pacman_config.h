// pacman_config.h
#pragma once
#include <config.h>


namespace pacman_config
{
PLAYER_PINS playerOne
{
    .IN1_A_PIN = 25,
    .IN2_A_PIN = 33,
    .PWM_A_PIN = 32,
    .IN1_B_PIN = 27,
    .IN2_B_PIN = 14,
    .PWM_B_PIN = 4,
    .STANDBY_PIN = 26
};

PLAYER_PINS playerTwo
{
    .IN1_A_PIN = 33,
    .IN2_A_PIN = 25,
    .PWM_A_PIN = 32,
    .IN1_B_PIN = 27,
    .IN2_B_PIN = 14,
    .PWM_B_PIN = 12,
    .STANDBY_PIN = 26
};

PWM_LIMITS pwmLimits
{
    .PWM_MIN = 0,
    .PWM_MAX = 255,
    .ANALOG_MIN = 0,
    .ANALOG_MAX = 4096
};

I2C_PINS lcdDisplay
{
    // .SDA_PIN = 7,
    // .SCL_PIN = 5,
    .ADDRESS = 0x27
};

JOYSTICK_PINS joyStick
{
    .SW_PIN = 0,
    .X_PIN = 0,
    .Y_PIN = 1,
    .UP_OR_RIGHT_THRES = 1840,
    .DOWN_OR_LEFT_THRES = 2900,
    .FLOOR_VAL = 300
};

COIN_ACCEPTOR_PINS coinSlot
{
    .TRIGGER_PIN = 2
};

I2C_PINS leftVerticalDistanceReader
{
    .ADDRESS = 0x30
};

I2C_PINS horizontalDistanceReader
{
    .ADDRESS = 0x32
};

I2C_PINS rightVerticalDistanceReader
{
    .ADDRESS = 0x34
};

};

