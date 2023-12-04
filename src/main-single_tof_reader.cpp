#include <Arduino.h>

#include <StandardCplusplus.h>
//#include <serstream>
#include <pacman_config.h>
//#include <Adafruit_VL53L0X.h>
#include <VL53L0X.h>
#include <Wire.h>

//include libraries here

VL53L0X* lox = new VL53L0X();
//VL53L0X lox;


void setup()
{
    Serial.begin(115200);
    Wire.begin();
    
    pinMode(5, OUTPUT);
    digitalWrite(5, HIGH);
    lox->setTimeout(500);
    while (!lox->init())
    {
        Serial.println("Failed to detect and initialize sensor!");
        delay(1000);
    }
    lox->startContinuous();
    //lox.startContinuous();
};

void loop()
{
    Serial.println(lox->readRangeContinuousMillimeters());
    //Serial.println(lox.readRangeContinuousMillimeters());
    delay(100);
};