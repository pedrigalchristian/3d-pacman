/**
 * @file main-testing.cpp
 * @brief Scratch program for testing libraries on the Uno
 *        (PlatformIO env: testing).
 *
 * Declares the same globals as the gameplay prototypes but only prints a
 * test value over Serial.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#include <Arduino.h> // boilerplate include files
#include <StandardCplusplus.h>
#include <serstream>


#include  <LiquidCrystal_I2C.h> // LCD Display external library
#include <pacman_config.h> // contains all config variables
#include <TimeLib.h>
#include <FastLED.h>
#include <string>
#include <menu_graph.h>
#include <state_node.h>
#include <event.h>
#include <sstream> // for trying to convert int to string in older c++ compiler version
#include <Ultrasonic.h>

using namespace std;

// <iostream> declares cout/cerr, but the application must define them
// because it's up to you what to do with them.
namespace std
{
  ohserialstream cout(Serial);
}

// Global Declarations
#define DELAY_TIME 2000
#define TRIG_PIN 12
#define ECHO_PIN 13
#define DATA_PIN 3 // for LED (pacman_config::ledDisplay.DATA_PIN is incompatible with FastLED)
#define NUM_LEDS 71 // for LED
#define MAX_LEFT_SENSOR_RANGE 290
#define MAX_RIGHT_SENSOR_RANGE 40
#define MAX_LEFT_LED_ID 24

StateNode insert2Coins("Insert 2 Coins"); // for UI
MenuGraph menu(insert2Coins); // for UI
LiquidCrystal_I2C lcd = LiquidCrystal_I2C(pacman_config::lcdDisplay.ADDRESS, 20, 4); // for UI
Ultrasonic rightSensor(TRIG_PIN, ECHO_PIN);
//Adafruit_VL53L0X leftSensor;
CRGB leds[NUM_LEDS];// for LED
signed short sec; // for LED
int scoreNum;

// Timer functions
void allowOneSec();
void allowHalfSec();

// Player UI display
void initUI();
void gamePlay();

// LED display
void initFastLED();
void initSensors();
void setColor(CRGB* ledsPointer, int n, CRGB color);
void setEveryOtherColor(CRGB* ledsPointer, int n, CRGB color);
void startLED();


/** @brief Open Serial and print a test value. */
void setup(void)
{
  Serial.begin(115200);
  cout<< 1<< endl;
  /*
  strings.push_back("Hello,");
  strings.push_back("world!");
  copy(strings.begin(),strings.end(),ostream_iterator<string>(cout," "));
  cout << endl;
  */
}

/** @brief Unused. */
void loop(void)
{
}

// vim:cin:ai:sts=2 sw=2 ft=cpp
