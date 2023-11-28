#include <Arduino.h>

#include <StandardCplusplus.h>
#include <serstream>

#include <vector>
#include <map>


#include <pacman_config.h>

namespace std
{
    ohserialstream cout(Serial);
}

void setup()
{
    Serial.begin(115200);

    Serial.println(pacman_config::playerOne.SPEED_PIN);
    // std::cout << "Hello, world." << std::endl;
    
    // std::cout << "Hi this include the string/vector" << std::endl;
    std::cout << pacman_config::pwmLimits.ANALOG_MAX << std::endl;
    std::cout << pacman_config::playerOne.INA_PIN << std::endl;

    std::string myNameIs = "Christian";

    std::cout << F("Hi my name is ") << myNameIs << std::endl;
}

void loop()
{
    
}