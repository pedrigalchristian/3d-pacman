#include <Arduino.h> // boilerplate include files
#include <StandardCplusplus.h>
#include <serstream>


#include  <LiquidCrystal_I2C.h> // LCD Display external library
#include <pacman_config.h> // contains all config variables

namespace std // boilerplate code
{
  ohserialstream cout(Serial);
}


void setup()
{
    Serial.begin(115200);

    LiquidCrystal_I2C lcd = LiquidCrystal_I2C(pacman_config::lcdDisplay.ADDRESS, 20, 4); // Initialize 20x4 Display

    lcd.init();
    lcd.backlight();
    lcd.setCursor(3,0);
    lcd.print("Hello, world!");
    lcd.setCursor(2,1);
    lcd.print("Ywrobot Arduino!");
    lcd.setCursor(0,2);
    lcd.print("Arduino LCM IIC 2004");
    lcd.setCursor(2,3);
    lcd.print("Power By Ec-yuan!");


}

void loop()
{

}

