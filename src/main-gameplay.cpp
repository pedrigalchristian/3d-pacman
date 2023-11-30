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

namespace std // boilerplate code
{
  ohserialstream cout(Serial);
}

// Global Declarations
#define DELAY_TIME 2000
#define DATA_PIN 3 // for LED (pacman_config::ledDisplay.DATA_PIN is incompatible with FastLED)
#define NUM_LEDS 71 // for LED
StateNode insert2Coins("Insert 2 Coins"); // for UI
MenuGraph menu(insert2Coins); // for UI
LiquidCrystal_I2C lcd = LiquidCrystal_I2C(pacman_config::lcdDisplay.ADDRESS, 20, 4); // for UI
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
void setColor(CRGB* ledsPointer, int n, CRGB color);
void setEveryOtherColor(CRGB* ledsPointer, int n, CRGB color);
void startLED();

void setup()
{
    Serial.begin(115200);
    initUI();
    initFastLED();
}

void loop()
{

  gamePlay();
  if (menu.getCurrentState().getName().at(0) == 'S') // If current state name is "SCORE : <scoreNum>"
  { 
    startLED();
  }

}


//////////////////////////////////////////////////////////////////////
void allowOneSec()
{
  delay(1000);
}

void allowHalfSec() 
{
  delay(500);
}

//////////////////////////////////////////////////////////////////////

void initUI()
{
  pinMode(pacman_config::joyStick.SW_PIN, INPUT);
  pinMode(pacman_config::joyStick.X_PIN, INPUT_PULLUP);
  pinMode(pacman_config::joyStick.Y_PIN, INPUT_PULLUP);
  pinMode(pacman_config::coinSlot.TRIGGER_PIN, INPUT);

  StateNode insert1Coin("Insert 1 Coin");
  StateNode startGame("Press to Start!");
  StateNode score("SCORE: 0");

  menu.addEdge(insert2Coins, InsertCoinEvent, insert1Coin);
  menu.addEdge(insert1Coin, InsertCoinEvent, startGame);
  menu.addEdge(startGame, PlayEvent, score);

  scoreNum = 0;

  lcd.init();

  lcd.backlight();
  std::string currrentState = menu.getCurrentState().getName();
  lcd.setCursor(3, 1);
  lcd.print(currrentState.c_str());
}

void gamePlay()
{
  int x = analogRead(pacman_config::joyStick.X_PIN); // returns a value between 0 and 255?
  int y = analogRead(pacman_config::joyStick.Y_PIN); // returns a value between 0 and 255?
  int notClicked = digitalRead(pacman_config::joyStick.SW_PIN); // returns a value between 0 and 1?
  int noCoin = digitalRead(pacman_config::coinSlot.TRIGGER_PIN);

  // lcd.backlight();
  // std::string currrentState = menu.getCurrentState().getName();
  // lcd.setCursor(3, 1);
  // lcd.print(currrentState.c_str());

  std::cout << "noCoin: " << noCoin << std::endl;

  if (!notClicked && menu.getCurrentState().getName() == "Press to Start!")
  {
    std::cout << "Starting gameplay" << std::endl;
    menu.transition(PlayEvent);
    delay(DELAY_TIME);
    lcd.clear();
    std::string currrentState = menu.getCurrentState().getName();
    lcd.setCursor(3, 1);
    lcd.print(currrentState.c_str());
  }

  if (!noCoin && (menu.getCurrentState().getName() == "Insert 2 Coins" || menu.getCurrentState().getName() == "Insert 1 Coin"))
  {
    std::cout << "Coin detected" << std::endl;
    menu.transition(InsertCoinEvent);
    delay(DELAY_TIME);
    delay(DELAY_TIME);
    lcd.clear();
    std::string currrentState = menu.getCurrentState().getName();
    lcd.setCursor(3, 1);
    lcd.print(currrentState.c_str());
  }

  if (!notClicked && menu.getCurrentState().getName().at(0) == 'S')
  {
    scoreNum += 1;
    // std::stringstream ss;
    // ss << scoreNum;
    // std::string scoreNumStr = ss.str();

    // std::cout << "New Score: " << scoreNumStr << std::endl;
    
  }
  

}

//////////////////////////////////////////////////////////////////////

void initFastLED()
{
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  // FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  sec = 0;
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

// Turns on FastLED. Color is based on a second timer (delays loop by a second)
void startLED()
{
  sec += 1;
  std::cout << sec << std::endl;

  if (sec <= 30) // If under 30 seconds since FastLED lit up
  {
    allowOneSec();
    setColor(leds, NUM_LEDS, CRGB::Green);
    FastLED.show();
  }
  else if (sec > 30 && sec < 60) // If between 30 sec and 60 sec
  {
    setEveryOtherColor(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
    allowHalfSec();

    setColor(leds, NUM_LEDS, CRGB::Green);
    FastLED.show();
    allowHalfSec();

  }
  else if (sec > 60) // When over a minute
  {
    setColor(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
    allowOneSec();
  }
}

//////////////////////////////////////////////////////////////////////



