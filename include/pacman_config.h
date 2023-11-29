// pacman_config.h
#include <config.h>


namespace pacman_config
{
PLAYER_PINS playerOne
{
    .SPEED_PIN = 1,
    .DIRECTION_PIN = 2,
    .PWM_PIN = 3,
    .INA_PIN = 4,
    .INB_PIN = 5
};

PLAYER_PINS playerTwo
{
    .SPEED_PIN = 1,
    .DIRECTION_PIN = 2,
    .PWM_PIN = 3,
    .INA_PIN = 4,
    .INB_PIN = 5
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
    .SDA_PIN = 7,
    .SCL_PIN = 5,
    .ADDRESS = 0x27
};

JOYSTICK_PINS joyStick
{
    .SW_PIN = 0,
    .X_PIN = 0,
    .Y_PIN = 1,
    .UP_OR_LEFT_THRES = 470,
    .DOWN_OR_RIGHT_THRES = 550,
};

COIN_ACCEPTOR_PINS coinSlot
{
    .TRIGGER_PIN = 2
};

LIGHT_PINS ledDisplay
{
    .DATA_PIN = 3
};
};

