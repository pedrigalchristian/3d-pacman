// config.h
/**
 * @file config.h
 * @brief Plain structs that group the pin assignments and limits of each
 *        hardware peripheral.
 *
 * These types hold no values themselves; concrete instances are declared in
 * pacman_config.h so that wiring changes only need to be made in one place.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once
#include <Arduino.h>


/**
 * @brief TB6612FNG motor-driver pins for one car (two motors, A and B).
 */
struct PLAYER_PINS
{
    uint16_t IN1_A_PIN;   ///< Motor A direction input 1.
    uint16_t IN2_A_PIN;   ///< Motor A direction input 2.
    uint16_t PWM_A_PIN;   ///< Motor A speed (PWM).
    uint16_t IN1_B_PIN;   ///< Motor B direction input 1.
    uint16_t IN2_B_PIN;   ///< Motor B direction input 2.
    uint16_t PWM_B_PIN;   ///< Motor B speed (PWM).
    uint16_t STANDBY_PIN; ///< Driver standby; held HIGH to enable the motors.

};

/**
 * @brief Ranges used to map joystick readings onto motor PWM duty cycles.
 */
struct PWM_LIMITS
{
    float PWM_MIN;    ///< Lowest PWM output.
    float PWM_MAX;    ///< Highest PWM output.
    float ANALOG_MIN; ///< Lowest accepted analog input.
    float ANALOG_MAX; ///< Highest accepted analog input.
};

/**
 * @brief I2C bus pins and device address (e.g. for the LCD).
 */
struct I2C_PINS
{
    uint16_t SDA_PIN; ///< I2C data pin.
    uint16_t SCL_PIN; ///< I2C clock pin.
    uint16_t ADDRESS; ///< 7-bit I2C device address.
};

/**
 * @brief CH-926 coin acceptor signal pin.
 */
struct COIN_ACCEPTOR_PINS
{
    uint16_t TRIGGER_PIN; ///< Pulled LOW when a coin is accepted.
};

/**
 * @brief Two-wire (TM1637-style) 7-segment display pins.
 */
struct DIGIT_DISPLAY_PINS
{
    uint16_t DATA_PIN; ///< Display data pin.
    uint16_t CLK_PIN;  ///< Display clock pin.
};

/**
 * @brief Analog joystick pins and the thresholds that turn it into a D-pad.
 */
struct JOYSTICK_PINS
{
    uint16_t SW_PIN;             ///< Push-button pin (LOW when pressed).
    uint16_t X_PIN;              ///< X-axis analog pin.
    uint16_t Y_PIN;              ///< Y-axis analog pin.
    uint16_t UP_OR_RIGHT_THRES;  ///< Readings above this count as up/right.
    uint16_t DOWN_OR_LEFT_THRES; ///< Readings below this count as down/left.
    uint16_t FLOOR_VAL;          ///< Motor speeds below this are set to 0.
};

/**
 * @brief Trigger pins for an MP3 sound module (one pin per clip).
 */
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

/**
 * @brief 16-channel analog demultiplexer pins (signal, 4 select lines, enable).
 */
struct DEMUX_PINS
{
    uint16_t SIG_PIN; ///< Common signal pin.
    uint16_t SI0_PIN; ///< Channel select bit 0.
    uint16_t SI1_PIN; ///< Channel select bit 1.
    uint16_t SI2_PIN; ///< Channel select bit 2.
    uint16_t SI3_PIN; ///< Channel select bit 3.
    uint16_t ENC_PIN; ///< Enable pin.
};

/**
 * @brief I2C multiplexer (TCA9548A-style) bus and address-select pins.
 */
struct DEMUX_12C_PINS
{
    uint16_t SDA_PIN; ///< I2C data pin.
    uint16_t SCL_PIN; ///< I2C clock pin.
    uint16_t A0_PIN;  ///< Address select bit 0.
    uint16_t A1_PIN;  ///< Address select bit 1.
    uint16_t A2_PIN;  ///< Address select bit 2.

};

/**
 * @brief Serial link pins on the primary controller (Arduino Uno).
 */
struct PRIMARY_CONTROLLER
{

    uint16_t SECONDARY_CONTROLLER_PIN_TX;
    uint16_t SECONDARY_CONTROLLER_PIN_RX;

};


/**
 * @brief Serial link pins on the secondary controller (base ESP32), which
 *        talks to both the primary and tertiary controllers.
 */
struct SECONDARY_CONTROLLER
{
    uint16_t PRIMARY_CONTROLLER_PIN_TX;
    uint16_t PRIMARY_CONTROLLER_PIN_RX;
    uint16_t TERTIARY_CONTROLLER_PIN_TX;
    uint16_t TERTIARY_CONTROLLER_PIN_RX;
};

/**
 * @brief Serial link pins on the tertiary controller (ESP32 on the car).
 */
struct TERTIARY_CONTROLLER
{
    uint16_t SECONDARY_CONTROLLER_PIN_TX;
    uint16_t SECONDARY_CONTROLLER_PIN_RX;
};


/**
 * @brief HC-SR04 ultrasonic distance sensor pins and usable range.
 */
struct ULTRASONIC_SENSOR
{
    uint16_t ECHO_PIN;         ///< Echo input pin.
    uint16_t TRIG_PIN;         ///< Trigger output pin.
    uint16_t MAX_SENSOR_RANGE; ///< Largest distance (cm) mapped onto the LEDs.
};

/**
 * @brief VL53L0X time-of-flight sensor settings.
 */
struct TOF_SENSOR
{
    uint16_t MAX_SENSOR_RANGE; ///< Largest distance (mm) mapped onto the LEDs.
    uint16_t SENSOR_XSHUT_PIN; ///< Shutdown pin; HIGH keeps the sensor on.
    uint16_t TIMEOUT;          ///< Read timeout in milliseconds.
};

/**
 * @brief WS2812B addressable LED strip size and data pin.
 */
struct LED_ARRAY
{
    const uint16_t NUM_LEDS; ///< Number of LEDs on the strip.
    const uint16_t DATA_PIN; ///< Data pin driving the strip.
};

/** @brief Drive direction reported by the car classes. */
enum DIRECTION : uint16_t { FORWARD = 1, REVERSE = 0 };
