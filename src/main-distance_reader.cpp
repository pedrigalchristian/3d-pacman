/**
 * @file main-distance_reader.cpp
 * @brief Read three VL53L0X sensors on one I2C bus
 *        (PlatformIO env: distance_reader).
 *
 * Each sensor boots with the same I2C address, so the sketch holds all of
 * them in reset with their XSHUT pins, then wakes them one at a time and
 * gives each a unique address (0x30, 0x31, 0x32). Adapted from the Robojax
 * dual-sensor example; the original notice is kept below.
 */
#include <Arduino.h>

/*
  * Original Library soruce: https://github.com/adafruit/Adafruit_VL53L0X
  * 
 * Using 2 VL53L0X Laser Distance Sensors
 * 
 * 
 * Watch video instructions for this code: https://youtu.be/0glBk917HPg
 * 
Updated by Ahmad Shamshiri in April 2020
 
 * in Ajax, Ontario, Canada. www.robojax.com
 * 
  Need wiring diagram from this code:  https://youtu.be/0glBk917HPg
  Purchase My Arduino course on Udemy.com http://robojax.com/L/?id=62
 * 

 * Get this code and other Arduino codes from Robojax.com
Learn Arduino step by step in structured course with all material, wiring diagram and library
all in once place. Purchase My course on Udemy.com http://robojax.com/L/?id=62

If you found this tutorial helpful, please support me so I can continue creating 
content like this. You can support me on Patreon http://robojax.com/L/?id=63

or make donation using PayPal http://robojax.com/L/?id=64

 *  * This code is "AS IS" without warranty or liability. Free to be used as long as you keep this note intact.* 
 * This code has been download from Robojax.com
    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include "Adafruit_VL53L0X.h"

// address we will assign if dual sensor is present
#define LOX1_ADDRESS 0x30
#define LOX2_ADDRESS 0x31
#define LOX3_ADDRESS 0x32
int sensor1,sensor2, sensor3;


// set the pins to shutdown
#define SHT_LOX1 5
#define SHT_LOX2 11
#define SHT_LOX3 7

// objects for the vl53l0x
Adafruit_VL53L0X* lox1 = NULL;
Adafruit_VL53L0X* lox2 = NULL;
Adafruit_VL53L0X* lox3 = NULL;


// this holds the measurement
VL53L0X_RangingMeasurementData_t measure1;
VL53L0X_RangingMeasurementData_t measure2;
VL53L0X_RangingMeasurementData_t measure3;


/*
    Reset all sensors by setting all of their XSHUT pins low for delay(100), then set all XSHUT high to bring out of reset
    Keep sensor #1 awake by keeping XSHUT pin high
    Put all other sensors into shutdown by pulling XSHUT pins low
    Initialize sensor #1 with lox.begin(new_i2c_address) Pick any number but 0x29 and it must be under 0x7F. Going with 0x30 to 0x3F is probably OK.
    Keep sensor #1 awake, and now bring sensor #2 out of reset by setting its XSHUT pin high.
    Initialize sensor #2 with lox.begin(new_i2c_address) Pick any number but 0x29 and whatever you set the first sensor to
 */
void setID() {
  // all reset
  digitalWrite(SHT_LOX1, LOW);    
  digitalWrite(SHT_LOX2, LOW);
  digitalWrite(SHT_LOX3, LOW);
  delay(100);

  // activating LOX1 and reseting LOX2
  digitalWrite(SHT_LOX1, HIGH);
  digitalWrite(SHT_LOX2, LOW);
  digitalWrite(SHT_LOX3, LOW);

  lox1 = new Adafruit_VL53L0X();

   lox1->begin(LOX1_ADDRESS);
   Serial.println(F("Success to boot first VL53L0X"));
   

  // initing LOX1
  if(!lox1->begin(LOX1_ADDRESS)) {
    Serial.println(F("Failed to boot first VL53L0X"));
    while(1);
  }
  delay(100);

  // activating LOX2
  digitalWrite(SHT_LOX1, LOW);
  delay(10);
  digitalWrite(SHT_LOX2, HIGH);
  delay(10);
  digitalWrite(SHT_LOX3, LOW);

   lox2 = new Adafruit_VL53L0X();

   lox2->begin(LOX2_ADDRESS);
    Serial.println(F("Success to boot second VL53L0X"));

  //initing LOX2
  if(!lox2->begin(LOX2_ADDRESS)) {
    Serial.println(F("Failed to boot second VL53L0X"));
    while(1);
  }

    // activating LOX3
  digitalWrite(SHT_LOX1, LOW);
  delay(10);
  digitalWrite(SHT_LOX2, LOW);
  delay(10);
  digitalWrite(SHT_LOX3, HIGH);

  lox3 = new Adafruit_VL53L0X();
  lox3->begin(LOX3_ADDRESS);
  Serial.println(F("Success to boot third VL53L0X"));
  // initing LOX3
  if(!lox3->begin(LOX3_ADDRESS)) {
    Serial.println(F("Failed to boot third VL53L0X"));
    while(1);
  }
  delay(100);


}

/**
 * @brief Take one reading from each sensor and print it in millimetres.
 */
void read_dual_sensors() {
  
  lox1->rangingTest(&measure1, true); // pass in 'true' to get debug data printout!
  lox2->rangingTest(&measure2, true); // pass in 'true' to get debug data printout!
  lox3->rangingTest(&measure3, true); // pass in 'true' to get debug data printout!

  // print sensor one reading
  Serial.print("1: ");
  if(measure1.RangeStatus != 4) {     // if not out of range
    sensor1 = measure1.RangeMilliMeter;    
    Serial.print(sensor1);
    Serial.print("mm");    
  } else {
    Serial.print("Out of range");
  }
  
  Serial.print(" ");

  // print sensor two reading
  Serial.print("2: ");
  if(measure2.RangeStatus != 4) {
    sensor2 = measure2.RangeMilliMeter;
    Serial.print(sensor2);
    Serial.print("mm");
  } else {
    Serial.print("Out of range");
  }
  Serial.print("3: ");
  if(measure2.RangeStatus != 4) {
    sensor2 = measure3.RangeMilliMeter;
    Serial.print(sensor2);
    Serial.print("mm");
  } else {
    Serial.print("Out of range");
  }
  
  Serial.println();
}

/** @brief Hold all sensors in reset, then assign their addresses. */
void setup() {
  Serial.begin(115200);

  // wait until serial port opens for native USB devices
  while (! Serial) { delay(1); }

  pinMode(SHT_LOX1, OUTPUT);
  pinMode(SHT_LOX2, OUTPUT);
  pinMode(SHT_LOX3, OUTPUT);

  Serial.println("Shutdown pins inited...");

  digitalWrite(SHT_LOX1, LOW);
  digitalWrite(SHT_LOX2, LOW);
  digitalWrite(SHT_LOX3, LOW);

  Serial.println("Both in reset mode...(pins are low)");
  
  
  Serial.println("Starting...");
  setID();
 
}

/** @brief Print all three readings once per second. */
void loop() {
   
  read_dual_sensors();
  delay(1000);
}