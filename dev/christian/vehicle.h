// vehicle.h
#pragma once
#include "FastLED.h"

class Vehicle
{
    public:
        virtual void Move(int x, int y) const = 0;
        virtual void Brake(int x, int y) const = 0;

};