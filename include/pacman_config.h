// pacman_config.h
/**
 * @file pacman_config.h
 * @brief Pin assignments and game constants for the Arduino Uno game board.
 *
 * Every hardware setting used by main-gameplay.cpp lives here, so rewiring a
 * peripheral or tuning the game only requires changing this file.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once
#include <config.h>

/// Number of LEDs on the map's WS2812B strip (one point each).
#define NUM_LEDS 71
/// Data pin for the LED strip (FastLED needs a compile-time constant).
#define DATA_PIN 3

/**
 * @brief Game-wide constants and peripheral configuration.
 */
namespace pacman_config
{
    /// Pause (ms) after each state change so the LCD can be read.
    static const uint16_t DELAY_TIME = 2000;
    /// Length of one round, in seconds.
    static const uint8_t GAME_TIME = 45;
    /// Highest LED index covered by the left (time-of-flight) sensor.
    static const uint8_t MAX_LEFT_LED_ID = 40;


    /// 20x4 I2C LCD on the default I2C pins.
    const I2C_PINS lcdDisplay
    {
        .SDA_PIN = 0,
        .SCL_PIN = 0,
        .ADDRESS = 0x27
    };

    /// Player joystick: button on pin 0, axes on pins 10 and 11.
    const JOYSTICK_PINS joyStick
    {
        .SW_PIN = 0,
        .X_PIN = 10,
        .Y_PIN = 11,
        .UP_OR_RIGHT_THRES = 550,
        .DOWN_OR_LEFT_THRES = 470,
        .FLOOR_VAL = 70
    };

    /// Coin acceptor signal pin.
    const COIN_ACCEPTOR_PINS coinSlot
    {
        .TRIGGER_PIN = 2
    };

    /// Right-hand ultrasonic sensor (range capped at 40 cm).
    const ULTRASONIC_SENSOR ultrasonicSensor
    {
        .ECHO_PIN = 13,
        .TRIG_PIN = 12,
        .MAX_SENSOR_RANGE = 40
    };

    /// Left-hand time-of-flight sensor (range capped at 235 mm).
    const TOF_SENSOR tofSensor
    {
        .MAX_SENSOR_RANGE = 235,
        .SENSOR_XSHUT_PIN = 5,
        .TIMEOUT = 500
    };


};
