// pacman.cpp
/**
 * @file cartoy.cpp
 * @brief Implementation of CarToy: motor direction, speed, and joystick
 *        steering.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */

#include <cartoy.h>
#include <pacman_config.h>


/**
 * @brief Store the driver pins, set them as outputs, and take the driver out
 *        of standby.
 */
CarToy::CarToy(uint16_t inAOnePin,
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

/** @brief Default destructor; no resources to release. */
CarToy::~CarToy() = default;

// Accessors: last commanded direction/speeds, and live reads of the direction pins.
uint16_t CarToy::getDirection() const { return m_dir; }
uint16_t CarToy::getSpeedA() const { return m_speedA; }
uint16_t CarToy::getSpeedB() const { return m_speedB; }
uint16_t CarToy::getinAOneValue() const { return Arduino_h::digitalRead(m_inAOnePin); }
uint16_t CarToy::getinATwoValue() const { return Arduino_h::digitalRead(m_inATwoPin); }
uint16_t CarToy::getinBOneValue() const { return Arduino_h::digitalRead(m_inBOnePin); }
uint16_t CarToy::getinBTwoValue() const { return Arduino_h::digitalRead(m_inBTwoPin); }


// Modifiers
/**
 * @brief Set both motors to spin forward.
 * @return DIRECTION::FORWARD
 */
uint16_t CarToy::moveForward()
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
uint16_t CarToy::moveBackward()
{
    digitalWrite(this->m_inAOnePin, LOW);
    digitalWrite(this->m_inATwoPin, HIGH);
    digitalWrite(this->m_inBOnePin, LOW);
    digitalWrite(this->m_inBTwoPin, HIGH);

    this->m_dir = DIRECTION::REVERSE;

    return this->m_dir;
}

/**  
* 5 Scenarios
* -Y => drive backwards ==> decrease both speedA and speedB equally
* +Y ==> drive forwards ==> increase both speedA and speedB equally
* -X ==> drive left ==> increase A (right) and decrease B (left)
* +X ==> drive right ==> increase B (right) and decrease A (left)
*
* @brief Steer the car from a joystick reading.
*
* Clamps both axes to the analog limits, maps Y onto a common forward/reverse
* speed, then adds or subtracts the mapped X value to turn. Speeds below the
* joystick floor are set to 0 before being written as PWM.
*
* @param x Joystick X reading.
* @param y Joystick Y reading.
*/

void CarToy::move(int x, int y)              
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
    else if ( x < pacman_config::pwmLimits.ANALOG_MIN )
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