/**
 * @file joy_stick.h
 * @brief Thin wrapper around a two-axis analog joystick.
 *
 * Stores the latest X/Y readings and compares them against the thresholds in
 * pacman_config::joyStick to decide which way the player is pushing.
 *
 * @warning The direction helpers reference `UP_OR_LEFT_THRES` and
 *          `DOWN_OR_RIGHT_THRES`, which do not exist in JOYSTICK_PINS (the
 *          fields are `UP_OR_RIGHT_THRES` and `DOWN_OR_LEFT_THRES`), so this
 *          header does not currently compile.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#include <Arduino.h>
#include <pacman_config.h>

/**
 * @brief Two-axis analog joystick.
 */
class JoyStick
{
    private:
        uint8_t x_pin; ///< Analog pin for the X axis.
        uint8_t y_pin; ///< Analog pin for the Y axis.
        int x;         ///< Last X reading.
        int y;         ///< Last Y reading.
    public:
        /**
         * @brief Configure both axis pins as pulled-up inputs.
         * @param x_pin Analog pin for the X axis.
         * @param y_pin Analog pin for the Y axis.
         */
        JoyStick(uint8_t x_pin, uint8_t y_pin)
        {
            this->x_pin = x_pin;
            this->y_pin = y_pin;
            pinMode(x_pin, INPUT_PULLUP);
            pinMode(y_pin, INPUT_PULLUP);
        }

        /**
         * @brief Read and store the X axis.
         * @return The new X reading.
         */
        int loopX()
        {
            this->x = analogRead(this->x_pin);
            return this->x;
        }

        /**
         * @brief Read and store the Y axis.
         * @return The new Y reading.
         */
        int loopY()
        {
            this->y = analogRead(this->y_pin);
            return this->y;
        }

        /** @brief Last stored X reading. */
        int getX()
        {
            return this->x;
        }

        /** @brief Last stored Y reading. */
        int getY()
        {
            return this->y;
        }

        /** @brief Overwrite the stored X reading. */
        void setX(int x)
        {
            this->x = x;
        }

        /** @brief Overwrite the stored Y reading. */
        void setY(int y)
        {
            this->y = y;
        }

        /**
         * @brief Whether the stored X reading means "left".
         * @param x Unused; the stored value is checked.
         */
        bool moveLeft(int x)
        {
            return this->x < pacman_config::joyStick.UP_OR_LEFT_THRES;
        }

        /**
         * @brief Whether the stored X reading means "right".
         * @param x Unused; the stored value is checked.
         */
        bool moveRight(int x)
        {
            return this->x > pacman_config::joyStick.DOWN_OR_RIGHT_THRES;
        }

        /**
         * @brief Whether the stored Y reading means "up".
         * @param y Unused; the stored value is checked.
         */
        bool moveUp(int y)
        {
            return this->y < pacman_config::joyStick.UP_OR_LEFT_THRES;
        }

        /**
         * @brief Whether the stored Y reading means "down".
         * @param y Unused; the stored value is checked.
         */
        bool moveDown(int y)
        {
            return this->y > pacman_config::joyStick.DOWN_OR_RIGHT_THRES;
        }
};
