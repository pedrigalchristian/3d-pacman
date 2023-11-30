#include <Arduino.h>
#include <pacman_config.h>

class JoyStick
{
    private:
        uint8_t x_pin;
        uint8_t y_pin;
        int x;
        int y;
    public:
        JoyStick(uint8_t x_pin, uint8_t y_pin)
        {
            this->x_pin = x_pin;
            this->y_pin = y_pin;
            pinMode(x_pin, INPUT_PULLUP);
            pinMode(y_pin, INPUT_PULLUP);
        }

        int loopX()
        {
            this->x = analogRead(this->x_pin);
            return this->x;
        }

        int loopY()
        {
            this->y = analogRead(this->y_pin);
            return this->y;
        }

        int getX()
        {
            return this->x;
        }

        int getY()
        {
            return this->y;
        }

        void setX(int x)
        {
            this->x = x;
        }

        void setY(int y)
        {
            this->y = y;
        }

        bool moveLeft(int x)
        {
            return this->x < pacman_config::joyStick.UP_OR_LEFT_THRES;
        }

        bool moveRight(int x)
        {
            return this->x > pacman_config::joyStick.DOWN_OR_RIGHT_THRES;
        }

        bool moveUp(int y)
        {
            return this->y < pacman_config::joyStick.UP_OR_LEFT_THRES;
        }

        bool moveDown(int y)
        {
            return this->y > pacman_config::joyStick.DOWN_OR_RIGHT_THRES;
        }
};