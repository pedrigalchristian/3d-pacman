/**
 * @file main-i2c_scanner.cpp
 * @brief Print the address of every device on the I2C bus every two seconds
 *        (PlatformIO env: i2c_scanner).
 *
 * Useful for finding the LCD and time-of-flight sensor addresses.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#include <Arduino.h>

#include <StandardCplusplus.h>
#include <serstream>
#include <pacman_config.h>

//include libraries here
#include <I2CScanner.h>
I2CScanner i2c_scanner;
#define LeftScanner pacman_config::leftVerticalDistanceReader
// Route std::cout to the Arduino Serial port.
namespace std
{
    ohserialstream cout(Serial);
};


/** @brief Open Serial and start the scanner. */
void setup()
{
    Serial.begin(115200);
    i2c_scanner.Init();
};

/** @brief Scan the bus, then wait two seconds. */
void loop()
{
    i2c_scanner.Scan();
    Arduino_h::delay(2000);
};