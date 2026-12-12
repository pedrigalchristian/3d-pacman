/**
 * @file main-single_tof_reader.cpp
 * @brief Stream readings from one VL53L0X time-of-flight sensor
 *        (PlatformIO env: single_tof_reader).
 *
 * Uses the Pololu VL53L0X library in continuous mode and prints the range in
 * millimetres every 100 ms.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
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


/**
 * @brief Enable the sensor via its XSHUT pin (5), retry init until it
 *        responds, then start continuous ranging.
 */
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

/** @brief Print the latest range (mm). */
void loop()
{
    Serial.println(lox->readRangeContinuousMillimeters());
    //Serial.println(lox.readRangeContinuousMillimeters());
    delay(100);
};