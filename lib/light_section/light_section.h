#pragma once
#include <StandardCplusplus.h>
#include <FastLED.h>
#include <vector>

class LightSection
{
    private:
        int sdaPin;
        int sclPin;
        int dataPin;
        int id;
        int color;
        boolean isBlinking;
        std::vector<int> leds;
    public:
        // Constructor(s)
        LightSection();
        LightSection(int sdaPin, int sclPin, int dataPin, int id, int color, std::vector<int> leds);
        // Accessor functions
        int getSDAPin();
        int getSCLPin();
        int getDataPin();
        int getID();
        int getColor();
        boolean getIsBlinking();
        std::vector<int> getLeds();
        // Modifier functions
        void setSDAPin(int sdaPin);
        void setSCLPin(int sclPin);
        void setDataPin(int dataPin);
        void setID(int id);
        void setColor(int color);
        void setLeds(std::vector<int> leds);
        void setIsBlinking(boolean isBlinking);
        // Additional functionality
        void turnOn();
        void turnOff();
};