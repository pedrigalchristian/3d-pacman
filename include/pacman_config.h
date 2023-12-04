// pacman_config.h
#pragma once
#include <config.h>


namespace pacman_config
{

I2C_PINS lcdDisplay
{
    .SDA_PIN = 0,
    .SCL_PIN = 0,
    .ADDRESS = 0x27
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

