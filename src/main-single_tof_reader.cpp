#include <Arduino.h>

#include <StandardCplusplus.h>
#include <serstream>
#include <pacman_config.h>
#include <Adafruit_VL53L0X.h>
#include <VL53L0X.h>
#include <Wire.h>

//include libraries here

Adafruit_VL53L0X* lox = new Adafruit_VL53L0X();
//VL53L0X lox;

namespace std
{
    ohserialstream cout(Serial);
};

void setup()
{
    Serial.begin(115200);
    pinMode(5, OUTPUT);
    digitalWrite(5, HIGH);
    lox->begin();
    //lox.startContinuous();
};

void loop()
{
    Serial.println(lox->readRange());
    //Serial.println(lox.readRangeContinuousMillimeters());
    delay(100);
};