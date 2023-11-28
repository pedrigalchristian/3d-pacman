#pragma once // To prevent compiling more than once
#include <StandardCplusplus.h>

enum Event : int16_t {
    TurnOn = 0,
    InsertCoin = 1,
    GoHome = 2,
    HowPlay = 3,
    StartGame = 4
};