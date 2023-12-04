#include <Arduino.h>

#include <StandardCplusplus.h>
#include <serstream>
#include <pacman_config.h>

//include libraries here
#include <I2CScanner.h>
I2CScanner i2c_scanner;
#define LeftScanner pacman_config::leftVerticalDistanceReader
namespace std
{
    ohserialstream cout(Serial);
};


void setup()
{
    Serial.begin(115200);
    i2c_scanner.Init();
};

void loop()
{
    i2c_scanner.Scan();
    Arduino_h::delay(2000);
};