// pacman_config.h
#pragma once
#include <config.h>

#define NUM_LEDS 71
#define DATA_PIN 3

namespace pacman_config
{
    static const uint16_t DELAY_TIME = 2000;
    static const uint8_t GAME_TIME = 45;
    static const uint8_t MAX_LEFT_LED_ID = 40;


    const I2C_PINS lcdDisplay
    {
        .SDA_PIN = 0,
        .SCL_PIN = 0,
        .ADDRESS = 0x27
    };

    const JOYSTICK_PINS joyStick
    {
        .SW_PIN = 0,
        .X_PIN = 10,
        .Y_PIN = 11,
        .UP_OR_RIGHT_THRES = 550,
        .DOWN_OR_LEFT_THRES = 470,
        .FLOOR_VAL = 70
    };

    const COIN_ACCEPTOR_PINS coinSlot
    {
        .TRIGGER_PIN = 2
    };

    const ULTRASONIC_SENSOR ultrasonicSensor
    {
        .ECHO_PIN = 13,
        .TRIG_PIN = 12,
        .MAX_SENSOR_RANGE = 40
    };

    const TOF_SENSOR tofSensor
    {
        .MAX_SENSOR_RANGE = 235,
        .SENSOR_XSHUT_PIN = 5,
        .TIMEOUT = 500
    };


};

