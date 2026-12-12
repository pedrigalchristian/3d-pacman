/**
 * @file main-template.cpp
 * @brief Starting point for a new PlatformIO environment.
 *
 * Copy this to src/main-<name>.cpp and add [env:<name>] to platformio.ini
 * (see docs/SOP-Create-New-Source-Codes.txt).
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#include <Arduino.h>

#include <StandardCplusplus.h>
#include <serstream>
#include <pacman_config.h>

//include libraries here


// Route std::cout to the Arduino Serial port.
namespace std
{
    ohserialstream cout(Serial);
};

/** @brief Open the Serial port. */
void setup()
{
    Serial.begin(115200);
};

/** @brief Main loop (empty). */
void loop()
{
    
};