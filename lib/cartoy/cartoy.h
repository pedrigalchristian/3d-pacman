//cartoy.h
#pragma once
#include <Arduino.h>
#include <config.h>

class CarToy
{
    private:

        uint16_t m_inAOnePin;
        uint16_t m_inATwoPin;
        uint16_t m_pwmAPin;
        uint16_t m_inBOnePin;
        uint16_t m_inBTwoPin;
        uint16_t m_pwmBPin;
        uint16_t m_standByPin;

        uint16_t m_dir;
        float m_speedA;
        float m_speedB;

                         
    public:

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