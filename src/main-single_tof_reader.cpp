#include <Arduino.h>

#include <StandardCplusplus.h>
#include <serstream>
#include <pacman_config.h>
#include <Adafruit_VL53L0X.h>

//include libraries here

Adafruit_VL53L0X* lox = new Adafruit_VL53L0X();

namespace std
{
    ohserialstream cout(Serial);
};

void setup()
{
    Serial.begin(115200);
    // pinMode(5, OUTPUT);
    // digitalWrite(5, HIGH);
    lox->begin();
};

void loop()
{
    std::cout << lox->readRange() << std::endl;
    delay(100);
};