// pacman_config.h
/**
 * @file pacman_config.h
 * @brief Pin assignments and limits for the ESP32 boards (car and base).
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once
#include <config.h>


/** @brief Peripheral configuration for the ESP32 boards. */
namespace pacman_config
{
/// Motor driver wiring for the first car.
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

/// Motor driver wiring for a second car (A-side inputs swapped).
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

/// 8-bit PWM output range and 12-bit ESP32 ADC input range.
PWM_LIMITS pwmLimits
{
    .PWM_MIN = 0,
    .PWM_MAX = 255,
    .ANALOG_MIN = 0,
    .ANALOG_MAX = 4096
};

/// 20x4 I2C LCD (default I2C pins).
I2C_PINS lcdDisplay
{
    // .SDA_PIN = 7,
    // .SCL_PIN = 5,
    .ADDRESS = 0x27
};

/// Joystick pins and thresholds, tuned for the ESP32's 12-bit ADC.
JOYSTICK_PINS joyStick
{
    .SW_PIN = 0,
    .X_PIN = 0,
    .Y_PIN = 1,
    .UP_OR_RIGHT_THRES = 1840,
    .DOWN_OR_LEFT_THRES = 2900,
    .FLOOR_VAL = 300
};

/// Coin acceptor signal pin.
COIN_ACCEPTOR_PINS coinSlot
{
    .TRIGGER_PIN = 2
};

/// I2C address assigned to the left vertical-path ToF sensor.
I2C_PINS leftVerticalDistanceReader
{
    .ADDRESS = 0x30
};

/// I2C address assigned to the horizontal-path ToF sensor.
I2C_PINS horizontalDistanceReader
{
    .ADDRESS = 0x32
};

/// I2C address assigned to the right vertical-path ToF sensor.
I2C_PINS rightVerticalDistanceReader
{
    .ADDRESS = 0x34
};

};

