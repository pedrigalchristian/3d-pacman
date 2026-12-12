// distane_reader.h
/**
 * @file distance_reader.h
 * @brief Unfinished base class for a distance sensor that lights the LED
 *        nearest to the measured position.
 *
 * @warning Work in progress: this header does not compile as written
 *          (`updateLED()` returns nothing and `mapDistanceToLED()` is
 *          incomplete). It is not included by any build environment.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once
#include <Arduino.h>
#include <FastLED.h>
#include <vector>

/**
 * @brief Abstract distance sensor tied to a strip of LEDs.
 *
 * Subclasses implement getDistance(); the base class is meant to translate
 * that distance into an LED index on the strip.
 */
class DistanceLED
{
    private:
        uint16_t m_lightPin; ///< Data pin of the LED strip.
    public:
        /**
         * @brief Copy the LED buffer and register it with FastLED.
         * @param leds LED buffer to drive.
         * @param lightPin Data pin of the LED strip.
         */
        DistanceLED(CRGB leds[], uint16_t lightPin) :
            m_lightPin(lightPin)
        {
            for (int i = 0; i < 100; i++)
            {
                m_leds[i] = leds[i];
            };

            FastLED.addLeds<NEOPIXEL, m_lightPin>(m_leds, (int) (sizeof(leds) / sizeof(leds[0]) ));
        }


        /**
         * @brief Read the sensor.
         * @return Measured distance in sensor units.
         */
        virtual uint16_t getDistance() const  = 0;

        /**
         * @brief Light the LED that matches the latest distance (not yet implemented).
         */
        uint16_t updateLED()
        {

        }
    private:
        /**
         * @brief Convert a distance into an LED index (not yet implemented).
         */
        void mapDistanceToLED()
        {
            FastLED
        }


};
