// pacman_config.h
#pragma once
#include <config.h>


namespace pacman_config
{
PLAYER_PINS playerOne
{
    .IN1_A_PIN = 26,
    .IN2_A_PIN = 25,
    .PWM_A_PIN = 33,
    .IN1_B_PIN = 14,
    .IN2_B_PIN = 12,
    .PWM_B_PIN = 13,
    .STANDBY_PIN = 27
};

PLAYER_PINS playerTwo
{
    .IN1_A_PIN = 26,
    .IN2_A_PIN = 25,
    .PWM_A_PIN = 33,
    .IN1_B_PIN = 14,
    .IN2_B_PIN = 12,
    .PWM_B_PIN = 13,
    .STANDBY_PIN = 27
};

PWM_LIMITS pwmLimits
{
    .PWM_MIN = 0,
    .PWM_MAX = 255,
    .ANALOG_MIN = 0,
    .ANALOG_MAX = 1023
};

I2C_PINS lcdDisplay
{
    .SDA_PIN = 0,
    .SCL_PIN = 0,
    .ADDRESS = 0x27
};

I2C_PINS leftVerticalDistanceReader
{
    .SDA_PIN = 0,
    .SCL_PIN = 0,
    .ADDRESS = 0x20
};

I2C_PINS horizontalDistanceReader
{
    .SDA_PIN = 0,
    .SCL_PIN = 0,
    .ADDRESS = 0x22
};

I2C_PINS rightVerticalDistanceReader
{
    .SDA_PIN = 0,
    .SCL_PIN = 0,
    .ADDRESS = 0x24
};

JOYSTICK_PINS joyStick
{
    .SW_PIN = 0,
    .X_PIN = 0,
    .Y_PIN = 1,
    .UP_OR_RIGHT_THRES = 550,
    .DOWN_OR_LEFT_THRES = 470,
    .FLOOR_VAL = 70
};

COIN_ACCEPTOR_PINS coinSlot
{
    .TRIGGER_PIN = 2
};


};

