#include <Arduino.h> // boilerplate include files
#include <StandardCplusplus.h>
#include <serstream>



#include <pacman_config.h> // contains all config variables
#include <TimeLib.h>
#include <FastLED.h>

namespace std // boilerplate code
{
  ohserialstream cout(Serial);
}

#define DELAY_TIME 2000
#define DATA_PIN 3
#define NUM_LEDS 1

CRGB leds[NUM_LEDS];

void setup()
{
    Serial.begin(115200);

    // Initializing pins as either (digital/binary) INPUT, (analog 0 to 255) INPUT_PULLUP, or (digital/binary) OUTPUT
    FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);

}

void loop()
{

  // Turn the LED on, then pause
  leds[0] = CRGB::Red;
  FastLED.show();
  delay(500);
  // Now turn the LED off, then pause
  leds[0] = CRGB::Black;
  FastLED.show();
  delay(500);


}

