//cartoy.h
/**
 * @file cartoy.h
 * @brief Two-motor toy car driven through a TB6612FNG H-bridge.
 *
 * Declares CarToy; the implementation is in cartoy.cpp. This is the
 * header/source split version of the Pacman class in pacman.h.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once
#include <Arduino.h>
#include <config.h>

/**
 * @brief Differential-drive car with two DC motors (A and B).
 *
 * Direction is set with the driver's IN1/IN2 pins and speed with PWM.
 */
class CarToy
{
    private:

        uint16_t m_inAOnePin;  ///< Motor A direction input 1.
        uint16_t m_inATwoPin;  ///< Motor A direction input 2.
        uint16_t m_pwmAPin;    ///< Motor A PWM speed pin.
        uint16_t m_inBOnePin;  ///< Motor B direction input 1.
        uint16_t m_inBTwoPin;  ///< Motor B direction input 2.
        uint16_t m_pwmBPin;    ///< Motor B PWM speed pin.
        uint16_t m_standByPin; ///< Driver standby pin.

        uint16_t m_dir;   ///< Current DIRECTION (FORWARD or REVERSE).
        float m_speedA;   ///< Current PWM duty for motor A.
        float m_speedB;   ///< Current PWM duty for motor B.


    public:

        /**
         * @brief Configure all driver pins as outputs and enable the driver.
         */
        CarToy(uint16_t inAOnePin,
               uint16_t inATwoPin,
               uint16_t pwmAPin,
               uint16_t inBOnePin,
               uint16_t inBTwoPin,
               uint16_t pwmBPin,
               uint16_t standByPin);
        ~CarToy();

        // Accessors
        uint16_t getDirection() const;
        uint16_t getSpeedA() const;
        uint16_t getSpeedB() const;
        uint16_t getinAOneValue() const;
        uint16_t getinATwoValue() const;
        uint16_t getinBOneValue() const;
        uint16_t getinBTwoValue() const;

        // Modifiers
        uint16_t moveForward();
        uint16_t moveBackward();
        void move(int x, int y);

};
