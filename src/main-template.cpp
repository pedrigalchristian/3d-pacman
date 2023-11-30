#include <Arduino.h>

#include <StandardCplusplus.h>
#include <serstream>
#include <pacman_config.h>

//include libraries here


namespace std
{
    ohserialstream cout(Serial);
};

void setup()
{
    Serial.begin(115200);
};

void loop()
{
    
};