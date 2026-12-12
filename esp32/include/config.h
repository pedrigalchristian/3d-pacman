// config.h
/**
 * @file config.h
 * @brief Plain structs that group the pin assignments and limits of each
 *        hardware peripheral (ESP32 copy).
 *
 * Concrete instances are declared in pacman_config.h.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once
#include <Arduino.h>


/** @brief TB6612FNG motor-driver pins for one car (two motors, A and B). */
struct PLAYER_PINS
{
    uint16_t IN1_A_PIN;
    uint16_t IN2_A_PIN;
    uint16_t PWM_A_PIN;
    uint16_t IN1_B_PIN;
    uint16_t IN2_B_PIN;
    uint16_t PWM_B_PIN;
    uint16_t STANDBY_PIN;

};

/** @brief Ranges used to map joystick readings onto motor PWM duty cycles. */
struct PWM_LIMITS
{
    float PWM_MIN;
    float PWM_MAX;
    float ANALOG_MIN;
    float ANALOG_MAX;
};

/** @brief Data pin for an LED strip. */
struct LIGHT_PINS
{
    uint16_t DATA_PIN;
};

/** @brief I2C bus pins and device address. */
struct I2C_PINS
{
    uint16_t SDA_PIN;
    uint16_t SCL_PIN;
    uint16_t ADDRESS;
};

/** @brief CH-926 coin acceptor signal pin. */
struct COIN_ACCEPTOR_PINS
{
    uint16_t TRIGGER_PIN;
};

/** @brief Two-wire (TM1637-style) 7-segment display pins. */
struct DIGIT_DISPLAY_PINS
{
    uint16_t DATA_PIN;
    uint16_t CLK_PIN;
};

/** @brief Analog joystick pins and the thresholds that turn it into a D-pad. */
struct JOYSTICK_PINS
{
    uint16_t SW_PIN;
    uint16_t X_PIN;
    uint16_t Y_PIN;
    uint16_t UP_OR_RIGHT_THRES;
    uint16_t DOWN_OR_LEFT_THRES;
    uint16_t FLOOR_VAL;
};

/** @brief Trigger pins for an MP3 sound module (one pin per clip). */
struct MP3_PLAYER_PINS
{
    uint16_t AUDIO_1_PIN;
    uint16_t AUDIO_2_PIN;
    uint16_t AUDIO_3_PIN;
    uint16_t AUDIO_4_PIN;
    uint16_t AUDIO_5_PIN;
    uint16_t AUDIO_6_PIN;
    uint16_t AUDIO_7_PIN;
};

/** @brief 16-channel analog demultiplexer pins (signal, 4 select lines, enable). */
struct DEMUX_PINS
{
    uint16_t SIG_PIN;
    uint16_t SI0_PIN;
    uint16_t SI1_PIN;
    uint16_t SI2_PIN;
    uint16_t SI3_PIN;
    uint16_t ENC_PIN;
};

/** @brief I2C multiplexer (TCA9548A-style) bus and address-select pins. */
struct DEMUX_12C_PINS
{
    uint16_t SDA_PIN;
    uint16_t SCL_PIN;
    uint16_t A0_PIN;
    uint16_t A1_PIN;
    uint16_t A2_PIN;

};

/** @brief Serial link pins on the primary controller (Arduino Uno). */
struct PRIMARY_CONTROLLER
{

    uint16_t SECONDARY_CONTROLLER_PIN_TX;
    uint16_t SECONDARY_CONTROLLER_PIN_RX;

};


/** @brief Serial link pins on the secondary controller (base ESP32). */
struct SECONDARY_CONTROLLER
{
    uint16_t PRIMARY_CONTROLLER_PIN_TX;
    uint16_t PRIMARY_CONTROLLER_PIN_RX;
    uint16_t TERTIARY_CONTROLLER_PIN_TX;
    uint16_t TERTIARY_CONTROLLER_PIN_RX;
};

/** @brief Serial link pins on the tertiary controller (ESP32 on the car). */
struct TERTIARY_CONTROLLER
{
    uint16_t SECONDARY_CONTROLLER_PIN_TX;
    uint16_t SECONDARY_CONTROLLER_PIN_RX;
};

/** @brief Drive direction reported by the car classes. */
enum DIRECTION : uint16_t { FORWARD = 1, REVERSE = 0 };

