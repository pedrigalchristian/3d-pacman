// distane_reader.h
#pragma once
#include <Arduino.h>
#include <FastLED.h>
#include <vector>

class DistanceLED
{
    private:
        uint16_t m_lightPin;
    public:
        DistanceLED(CRGB leds[], uint16_t lightPin) :
            m_lightPin(lightPin)
        {
            for (int i = 0; i < 100; i++)
            {
                m_leds[i] = leds[i];
            };

            FastLED.addLeds<NEOPIXEL, m_lightPin>(m_leds, (int) (sizeof(leds) / sizeof(leds[0]) ));
        }
        
        
        virtual uint16_t getDistance() const  = 0;
        uint16_t updateLED()
        {
            
        }
    private:
        void mapDistanceToLED()
        {
            FastLED
        }


};