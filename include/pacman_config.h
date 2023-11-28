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

};
