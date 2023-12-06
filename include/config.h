// config.h
#pragma once
#include <Arduino.h>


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

struct PWM_LIMITS
{
    float PWM_MIN;
    float PWM_MAX;
    float ANALOG_MIN;
    float ANALOG_MAX;
};

struct I2C_PINS
{
    uint16_t SDA_PIN;
    uint16_t SCL_PIN;
    uint16_t ADDRESS;
};

struct COIN_ACCEPTOR_PINS
{
    uint16_t TRIGGER_PIN;
};

struct DIGIT_DISPLAY_PINS
{
    uint16_t DATA_PIN;
    uint16_t CLK_PIN;
};

struct JOYSTICK_PINS
{
    uint16_t SW_PIN;
    uint16_t X_PIN;
    uint16_t Y_PIN;
    uint16_t UP_OR_RIGHT_THRES;
    uint16_t DOWN_OR_LEFT_THRES;
    uint16_t FLOOR_VAL;
};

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

struct DEMUX_PINS
{
    uint16_t SIG_PIN;
    uint16_t SI0_PIN;
    uint16_t SI1_PIN;
    uint16_t SI2_PIN;
    uint16_t SI3_PIN;
    uint16_t ENC_PIN;
};

struct DEMUX_12C_PINS
{
    uint16_t SDA_PIN;
    uint16_t SCL_PIN;
    uint16_t A0_PIN;
    uint16_t A1_PIN;
    uint16_t A2_PIN;

};

struct PRIMARY_CONTROLLER
{

    uint16_t SECONDARY_CONTROLLER_PIN_TX;
    uint16_t SECONDARY_CONTROLLER_PIN_RX;

};


struct SECONDARY_CONTROLLER
{
    uint16_t PRIMARY_CONTROLLER_PIN_TX;
    uint16_t PRIMARY_CONTROLLER_PIN_RX;
    uint16_t TERTIARY_CONTROLLER_PIN_TX;
    uint16_t TERTIARY_CONTROLLER_PIN_RX;
};

struct TERTIARY_CONTROLLER
{
    uint16_t SECONDARY_CONTROLLER_PIN_TX;
    uint16_t SECONDARY_CONTROLLER_PIN_RX;
};


struct ULTRASONIC_SENSOR
{
    uint16_t ECHO_PIN;
    uint16_t TRIG_PIN;
    uint16_t MAX_SENSOR_RANGE;
};

struct TOF_SENSOR
{
    uint16_t MAX_SENSOR_RANGE;
    uint16_t SENSOR_XSHUT_PIN;
    uint16_t TIMEOUT;
};

struct LED_ARRAY
{
    const uint16_t NUM_LEDS;
    const uint16_t DATA_PIN;
};

enum DIRECTION : uint16_t { FORWARD = 1, REVERSE = 0 };
