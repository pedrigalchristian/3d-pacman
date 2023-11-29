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
#define NUM_LEDS 5

CRGB leds[NUM_LEDS];
signed short sec;
void allowOneSec();
void setColor(CRGB* ledsPointer, int n, CRGB color);
void setEveryOtherColor(CRGB* ledsPointer, int n, CRGB color);

void setup()
{
    Serial.begin(115200);

    // Initializing pins as either (digital/binary) INPUT, (analog 0 to 255) INPUT_PULLUP, or (digital/binary) OUTPUT
    FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
    sec = 0;
}

void loop()
{

  // allowOneSec();
  sec += 1;
  std::cout << sec << std::endl;

  // std::cout << millis() << std::endl;

  if (sec <= 30) 
  {
    allowOneSec();
    setColor(leds, NUM_LEDS, CRGB::Green);
    FastLED.show();
  }
  else if (sec > 30 && sec < 60)
  {
    setEveryOtherColor(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
    delay(500);

    setColor(leds, NUM_LEDS, CRGB::Green);
    FastLED.show();
    delay(500);
  }
  else if (sec > 60)
  {
    setColor(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
    allowOneSec();
    
  }

  


}

void allowOneSec()
{
  delay(1000);
}

void setColor(CRGB* ledsPointer, int n, CRGB color)
{
  for (int i = 0; i < n; i++)
  {
    *(ledsPointer + i) = color;
  }
}


void setEveryOtherColor(CRGB* ledsPointer, int n, CRGB color)
{
  for (int i = 0; i < n; i++)
  {
    if (i % 2 != 0) // every odd index
    {
      *(ledsPointer + i) = color;
    }
  } 
}




