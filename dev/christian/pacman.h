// pacman.h
#pragma once

#include "vehicle.h"
#include "FastLED.h"


class Pacman : public Vehicle
{   
    private:
        CRGB m_color;
        uint16_t m_id;
        uint16_t m_score;
    public:
        Pacman();
        void Move(int x, int y) const;
        void Brake(int x, int y) const;
        
};