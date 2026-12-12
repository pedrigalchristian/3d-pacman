/**
 * @file main-light_section_display.cpp
 * @brief Prototype that combines the LCD menu with an LED countdown timer
 *        (PlatformIO env: light_section_display).
 *
 * After two coins and a button press the LED strip shows the time left:
 * solid green for 30 s, blinking for the next 30 s, then red.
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
#include <arduino-timer.h>
#include <sstream>

namespace std // boilerplate code
{
  ohserialstream cout(Serial);
}

// Declarations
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
// auto timer = timer_create_default();


// Player UI display
void initUI();
std::string prePlayUI();
void gamePlayUI();

// LED display
void initFastLED();
void setColor(CRGB* ledsPointer, int n, CRGB color);
void setEveryOtherColor(CRGB* ledsPointer, int n, CRGB color);
void startLED();

// TESTING
void gamePlay();

/** @brief Start Serial, the menu UI, and the LED strip. */
void setup()
{
    Serial.begin(115200);
    initUI();
    initFastLED();
}

/** @brief Advance the menu, and run the LED timer once the score state is reached. */
void loop()
{
  // if (prePlayUI() == "Play!")
  // {
  //   gamePlayUI();
  //   startLED();
  // }
  std::cout << "Test" << std::endl;
  gamePlay();
  if (menu.getCurrentState().getName().at(0) == 'S')
  { 
    startLED();
  }

}


//////////////////////////////////////////////////////////////////////
/** @brief Block for one second. */
void allowOneSec()
{
  delay(1000);
}

/** @brief Block for half a second. */
void allowHalfSec() 
{
  delay(500);
}

//////////////////////////////////////////////////////////////////////

/**
 * @brief Configure input pins, build the menu graph, and show the first
 *        state on the LCD.
 */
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

/**
 * @brief Handle coin and button input before the game starts.
 * @return The current menu state's name, or "Play!" once the game has started.
 */
std::string prePlayUI()
{ 
  if (menu.getCurrentState().getName() == "Play!" || menu.getCurrentState().getName().at(0) == 'S')
  {
    return "Play!";
  }

  int x = analogRead(pacman_config::joyStick.X_PIN); // returns a value between 0 and 255?
  int y = analogRead(pacman_config::joyStick.Y_PIN); // returns a value between 0 and 255?
  int notClicked = digitalRead(pacman_config::joyStick.SW_PIN); // returns a value between 0 and 1?
  int noCoin = digitalRead(pacman_config::coinSlot.TRIGGER_PIN);

  lcd.backlight();
  std::string currrentState = menu.getCurrentState().getName();
  lcd.setCursor(3, 1);
  lcd.print(currrentState.c_str());

  std::cout << noCoin << std::endl;

  if (!notClicked && menu.getCurrentState().getName() == "Press to Start!")
  {
    menu.transition(PlayEvent);
    delay(DELAY_TIME);
    lcd.clear();
  }

  if (!noCoin && (menu.getCurrentState().getName() == "Insert 2 Coins" || menu.getCurrentState().getName() == "Insert 1 Coin"))
  {
    std::cout << "Coin detected" << std::endl;
    menu.transition(InsertCoinEvent);
    delay(DELAY_TIME);
    delay(DELAY_TIME);
    lcd.clear();
  }

  return menu.getCurrentState().getName();;
}

/** @brief Move from "Play!" to the score state and show it on the LCD. */
void gamePlayUI()
{
  if (menu.getCurrentState().getName() == "Play!")
  {
    menu.transition(ScoreEvent);
    delay(DELAY_TIME);
    std::string currrentState = menu.getCurrentState().getName();
    std::cout << currrentState << std::endl;
    lcd.setCursor(3, 1);
    lcd.print(currrentState.c_str());
  }


  // int notClicked2 = digitalRead(pacman_config::joyStick.SW_PIN); // returns a value between 0 and 1?

  // std::cout << "notClicked: " << notClicked2 << std::endl;

  // if (!notClicked2)
  // {
  //   scoreNum += 1;
  //   char scoreStr[512];
  //   std::string newScore = "SCORE: " + sprintf(scoreStr, "%d", scoreNum);
  //   menu.getCurrentState().setName(newScore);
  //   std::cout << "New Score: " << newScore << std::endl;
  // }

}

/**
 * @brief Read the inputs, advance the menu, and count button presses as
 *        points while in the score state.
 */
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

/** @brief Register the LED strip with FastLED and reset the timer. */
void initFastLED()
{
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  // FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  sec = 0;
}

/**
 * @brief Set every LED to one color.
 * @param ledsPointer LED array
 * @param n Number of LEDs
 * @param color Color to apply
 */
void setColor(CRGB* ledsPointer, int n, CRGB color)
{
  for (int i = 0; i < n; i++)
  {
    *(ledsPointer + i) = color;
  }
}


/**
 * @brief Set every odd-indexed LED to one color.
 * @param ledsPointer LED array
 * @param n Number of LEDs
 * @param color Color to apply
 */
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

/**
 * @brief Advance the LED countdown by one tick (about one second).
 *
 * Green for ticks 1-30, blinking green for 31-59, red after 60.
 */
void startLED()
{
  sec += 1;
  std::cout << sec << std::endl;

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
    allowHalfSec();

    setColor(leds, NUM_LEDS, CRGB::Green);
    FastLED.show();
    allowHalfSec();

  }
  else if (sec > 60)
  {
    setColor(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
    allowOneSec();
  }
}

//////////////////////////////////////////////////////////////////////



