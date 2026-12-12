//pacman.h
/**
 * @file pacman.h
 * @brief Header-only two-motor "Pacman" car for the ESP32 on the car.
 *
 * Extends the Uno version with in-place turning and move2(), a D-pad style
 * controller that works around the joystick's coupled X/Y readings.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once
#include <Arduino.h>
#include <config.h>
#include <pacman_config.h>

/**
 * @brief Differential-drive Pacman car with two DC motors (A and B) on a
 *        TB6612FNG driver.
 */
class Pacman
{
    private:

        uint16_t m_inAOnePin; ///< Motor A direction input 1.
        uint16_t m_inATwoPin; ///< Motor A direction input 2.
        uint16_t m_pwmAPin; ///< Motor A PWM speed pin.
        uint16_t m_inBOnePin; ///< Motor B direction input 1.
        uint16_t m_inBTwoPin; ///< Motor B direction input 2.
        uint16_t m_pwmBPin; ///< Motor B PWM speed pin.
        uint16_t m_standByPin; ///< Driver standby pin.

        uint16_t m_dir; ///< Current DIRECTION (FORWARD or REVERSE).
        float m_speedA; ///< Current PWM duty for motor A.
        float m_speedB; ///< Current PWM duty for motor B.

                         
    public:

        /**
         * @brief Store the driver pins, set them as outputs, and take the
         *        driver out of standby.
         */
        Pacman(uint16_t inAOnePin,
               uint16_t inATwoPin,
               uint16_t pwmAPin,
               uint16_t inBOnePin,
               uint16_t inBTwoPin,
               uint16_t pwmBPin,
               uint16_t standByPin) :
                    m_inAOnePin(inAOnePin),
                    m_inATwoPin(inATwoPin),
                    m_pwmAPin(pwmAPin),
                    m_inBOnePin(inBOnePin),
                    m_inBTwoPin(inBTwoPin),
                    m_pwmBPin(pwmBPin),
                    m_standByPin(standByPin)
            {
            Arduino_h::pinMode(m_inAOnePin, OUTPUT);
            Arduino_h::pinMode(m_inATwoPin, OUTPUT);
            Arduino_h::pinMode(m_pwmAPin, OUTPUT);
            Arduino_h::pinMode(m_inBOnePin, OUTPUT);
            Arduino_h::pinMode(m_inBTwoPin, OUTPUT);
            Arduino_h::pinMode(m_pwmBPin, OUTPUT);
            Arduino_h::pinMode(m_standByPin, OUTPUT);

            Arduino_h::digitalWrite(m_standByPin, HIGH);
        };
        ~Pacman() = default;

        // Accessors: last commanded direction/speeds, and live reads of the direction pins.
        uint16_t getDirection() const { return m_dir; }
        uint16_t getSpeedA() const { return m_speedA; }
        uint16_t getSpeedB() const { return m_speedB; }
        uint16_t getinAOneValue() const { return Arduino_h::digitalRead(m_inAOnePin); }
        uint16_t getinATwoValue() const { return Arduino_h::digitalRead(m_inATwoPin); }
        uint16_t getinBOneValue() const { return Arduino_h::digitalRead(m_inBOnePin); }
        uint16_t getinBTwoValue() const { return Arduino_h::digitalRead(m_inBTwoPin); }


        /**
         * @brief Set both motors to spin forward.
         * @return DIRECTION::FORWARD
         */
        uint16_t moveForward()
        {
            digitalWrite(this->m_inAOnePin, HIGH);
            digitalWrite(this->m_inATwoPin, LOW);
            digitalWrite(this->m_inBOnePin, HIGH);
            digitalWrite(this->m_inBTwoPin, LOW);

            this->m_dir = DIRECTION::FORWARD;

            return this->m_dir;

        }

        /**
         * @brief Set both motors to spin in reverse.
         * @return DIRECTION::REVERSE
         */
        uint16_t moveBackward()
        {
            digitalWrite(this->m_inAOnePin, LOW);
            digitalWrite(this->m_inATwoPin, HIGH);
            digitalWrite(this->m_inBOnePin, LOW);
            digitalWrite(this->m_inBTwoPin, HIGH);

            this->m_dir = DIRECTION::REVERSE;

            return this->m_dir;
        }

        /** @brief Spin in place to the right (motors in opposite directions). */
        void turnRight()
        {
            digitalWrite(this->m_inAOnePin, LOW);
            digitalWrite(this->m_inATwoPin, HIGH);
            digitalWrite(this->m_inBOnePin, HIGH);
            digitalWrite(this->m_inBTwoPin, LOW);

        }

        /** @brief Spin in place to the left (motors in opposite directions). */
        void turnLeft()
        {
            digitalWrite(this->m_inAOnePin, HIGH);
            digitalWrite(this->m_inATwoPin, LOW);
            digitalWrite(this->m_inBOnePin, LOW);
            digitalWrite(this->m_inBTwoPin, HIGH);
        }

        /**  
        * 5 Scenarios
        * -Y => drive backwards ==> decrease both speedA and speedB equally
        * +Y ==> drive forwards ==> increase both speedA and speedB equally
        * -X ==> drive left ==> increase A (right) and decrease B (left)
        * +X ==> drive right ==> increase B (right) and decrease A (left)
        *
        * @brief Steer the car proportionally from a joystick reading.
        *
        * Clamps both axes, maps Y onto a common forward/reverse speed, then
        * adds or subtracts the mapped X value to turn. Speeds below the
        * joystick floor are set to 0 before being written as PWM.
        *
        * @param x Joystick X reading.
        * @param y Joystick Y reading.
        */
        void move(int x, int y)              
        {

            x = (float)x;
            if ( x > pacman_config::pwmLimits.ANALOG_MAX )
            {
                x = pacman_config::pwmLimits.ANALOG_MAX;
            }
            else if (x < pacman_config::pwmLimits.ANALOG_MIN)
            {
                x = pacman_config::pwmLimits.ANALOG_MIN;
            }

            y = (float)y;
            if ( y > pacman_config::pwmLimits.ANALOG_MAX )
            {
                y = pacman_config::pwmLimits.ANALOG_MAX;
            }
            else if ( y < pacman_config::pwmLimits.ANALOG_MIN )
            {
                y = pacman_config::pwmLimits.ANALOG_MIN;
            }

            if ( y > pacman_config::joyStick.UP_OR_RIGHT_THRES)
            {
                this->m_speedA = map(y,
                                        0,
                                        pacman_config::joyStick.UP_OR_RIGHT_THRES,
                                        pacman_config::pwmLimits.PWM_MIN,
                                        pacman_config::pwmLimits.PWM_MAX);
                this->m_speedB = map(y,
                                    0,
                                    pacman_config::joyStick.UP_OR_RIGHT_THRES,
                                    pacman_config::pwmLimits.PWM_MIN,
                                    pacman_config::pwmLimits.PWM_MAX);
                this->moveForward();

            }
            else if ( y < pacman_config::joyStick.DOWN_OR_LEFT_THRES)
            {
                this->m_speedA = map(y,
                                        0,
                                        pacman_config::joyStick.DOWN_OR_LEFT_THRES,
                                        pacman_config::pwmLimits.PWM_MIN,
                                        pacman_config::pwmLimits.PWM_MAX);
                this->m_speedB = map(y,
                                        0,
                                        pacman_config::joyStick.DOWN_OR_LEFT_THRES,
                                        pacman_config::pwmLimits.PWM_MIN,
                                        pacman_config::pwmLimits.PWM_MAX);
                this->moveBackward();

            }
            if ( x > pacman_config::joyStick.UP_OR_RIGHT_THRES)
            {
                int xMapped = map(x,
                                        0,
                                        pacman_config::joyStick.UP_OR_RIGHT_THRES,
                                        pacman_config::pwmLimits.PWM_MIN,
                                        pacman_config::pwmLimits.PWM_MAX);
                
                (this->m_speedA)-=xMapped;
                (this->m_speedB)+=xMapped;

            }
            else if ( x < pacman_config::joyStick.DOWN_OR_LEFT_THRES)
            {
                int xMapped = map(x,
                                        0,
                                        pacman_config::joyStick.DOWN_OR_LEFT_THRES,
                                        pacman_config::pwmLimits.PWM_MIN,
                                        pacman_config::pwmLimits.PWM_MAX);
                
                (this->m_speedA)+=xMapped;
                (this->m_speedB)-=xMapped;
            }

            if ( this->m_speedA < pacman_config::joyStick.FLOOR_VAL)
            {
                this->m_speedA = 0;
            }
            if ( this->m_speedB < pacman_config::joyStick.FLOOR_VAL)
            {
                this->m_speedB = 0;
            }

            Arduino_h::analogWrite(this->m_pwmAPin, this->m_speedA);
            Arduino_h::analogWrite(this->m_pwmBPin, this->m_speedB);

        }  
        /**
         * @brief Steer the car treating the joystick as a D-pad.
         *
         * The joystick's axes are not independent (see README, "Joystick
         * Nonlinearity"), so instead of proportional control this picks one
         * of four fixed actions: forward or reverse at 3/4 speed, or spin
         * right or left at 2/3 speed. Otherwise the motors stop.
         *
         * @param x Joystick X reading.
         * @param y Joystick Y reading.
         */
        void move2(int x, int y)
        {
            x = (float)x;
            if ( x > pacman_config::pwmLimits.ANALOG_MAX )
            {
                x = pacman_config::pwmLimits.ANALOG_MAX;
            }
            else if (x < pacman_config::pwmLimits.ANALOG_MIN)
            {
                x = pacman_config::pwmLimits.ANALOG_MIN;
            }

            y = (float)y;
            if ( y > pacman_config::pwmLimits.ANALOG_MAX )
            {
                y = pacman_config::pwmLimits.ANALOG_MAX;
            }
            else if ( y < pacman_config::pwmLimits.ANALOG_MIN )
            {
                y = pacman_config::pwmLimits.ANALOG_MIN;
            } 

            // Joystick facing forward
            if ( x < pacman_config::joyStick.FLOOR_VAL )
            {
                
                m_speedA = pacman_config::pwmLimits.PWM_MAX * 3 / 4;
                m_speedB = pacman_config::pwmLimits.PWM_MAX * 3 / 4;
                moveForward();
            }
            else if ( x > ( pacman_config::pwmLimits.ANALOG_MAX - pacman_config::joyStick.FLOOR_VAL) )
            {
                if ( y > ( pacman_config::pwmLimits.ANALOG_MAX - pacman_config::joyStick.FLOOR_VAL) )
                {
                    turnRight();
                    m_speedA = pacman_config::pwmLimits.PWM_MAX * 2 / 3;
                    m_speedB = pacman_config::pwmLimits.PWM_MAX * 2 / 3;
                }
                else
                {
                    moveBackward();
                    m_speedA = pacman_config::pwmLimits.PWM_MAX * 3 / 4;
                    m_speedB = pacman_config::pwmLimits.PWM_MAX * 3 / 4;
                }

            }
            if ( x < pacman_config::joyStick.DOWN_OR_LEFT_THRES && x > pacman_config::joyStick.UP_OR_RIGHT_THRES)
            {
                if ( y  < pacman_config::joyStick.UP_OR_RIGHT_THRES )
                {
                    turnLeft();
                    m_speedA = pacman_config::pwmLimits.PWM_MAX * 2 / 3;
                    m_speedB = pacman_config::pwmLimits.PWM_MAX * 2 / 3;
                }
                else
                {
                    m_speedA = 0;
                    m_speedB = 0;
                }
            }

            Arduino_h::analogWrite(m_pwmAPin, m_speedA);
            Arduino_h::analogWrite(m_pwmBPin, m_speedB);

        }

};

