/**
 * @file main-gameplay.cpp
 * @brief 3D Pacman Gameplay using Distance Sensors and LED Arrays
 *
 * State-Machine-oriented file containing behaviors between LED Array,
 * distance sensor objects, LCD display.
 * 
 * Software objects include a timer (based on the polling method), score, 
 * states, and boolean array of trampledOver leds.
 * 
 * HOW TO PLAY:
 * 1. Insert 2 Coins
 * 2. Press Joystick to Start Game
 * 3. Drive "Pacman" Car object around Map to turn all Leds to Green within time limit.
 * 4. Timer ends, score is posted, and game resets.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 * @version v0.0.1
 * @date   December 3, 2023
 *
 * PlatformIO env: gameplay (Arduino Uno). This is the program used in the
 * final build.
 */

#include <Arduino.h>
#include <StandardCplusplus.h>
#include <string>

#include  <LiquidCrystal_I2C.h>
#include <FastLED.h>
#include <Ultrasonic.h>
#include <TimeLib.h>
#include <VL53L0X.h>

#include <pacman_config.h>

/// Print a label, a value, and a delimiter on one Serial line.
#define printOut(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)

/**
* @brief LCD Object of 20x4 display
*/
LiquidCrystal_I2C lcd = LiquidCrystal_I2C(pacman_config::lcdDisplay.ADDRESS, 20, 4);

/**
* @brief HC-204 Sensor
*/
Ultrasonic rightSensor(pacman_config::ultrasonicSensor.TRIG_PIN,
                       pacman_config::ultrasonicSensor.ECHO_PIN);

/**
* @brief Led Array of type CRGB
*/
CRGB leds[NUM_LEDS];

/**
* @brief Boolean array that corresponds to leds object
*/
bool isTrampledOver[NUM_LEDS];

/**
* @brief VL53L0X Time-of-Flight sensor
*/
VL53L0X* leftSensor = new VL53L0X();

/**
* @brief score
*/
uint8_t scoreNum;

/**
* @brief current state
*/
int stateIndex = 0;

/**
* @brief current time 
*/
uint8_t currTime = 0;

/**
* @brief starting time 
*/
uint8_t startTime = 0;

/**
* @brief state indexed by integers
*/
enum StateIndex
{
  Insert2CoinsIndex = 0,
  Insert1CoinIndex = 1,
  PressToStartIndex = 2,
  ScoreIndex = 4,
  ResetIndex = 5
};

/**
* @brief Strings associate with State
*/
std::string stateNames[] = 
{
  "Insert 2 Coins",
  "Insert 1 Coin",
  "Press to Start!",
  "Score"
};

void initUI();
void gamePlay();
void initFastLED();
void setColor(CRGB* ledsPointer, int n, CRGB color);
void setEveryOtherColor(CRGB* ledsPointer, int n, CRGB color);
void startLED(int sec);
void mapDistanceToLed();
int updateScore();
void initSensors();

/**
* @brief Setup
*/
void setup()
{
    Serial.begin(115200);
    Wire.begin();

      
    pinMode(pacman_config::joyStick.SW_PIN, INPUT);
    pinMode(pacman_config::coinSlot.TRIGGER_PIN, INPUT);

    scoreNum = 0;

    initUI();
    initSensors();
    initFastLED();
}

/**
* @brief Main loop
*/
void loop()
{
  gamePlay();

  if ( stateIndex == ScoreIndex )
  { 
    
    mapDistanceToLed();
    updateScore();

    // Polling method: updates second without blocking rest of program
    currTime = (second() - startTime) % 60;
    if ( currTime - startTime >= 60 ){
      currTime = pacman_config::GAME_TIME;
    }
    
    // Starts LED timer countdown
    startLED(currTime);
    
    // Writes score on row = 1, col = 3
    lcd.setCursor(3,1);
    lcd.print(F("Score: "));
    // Writes score dynamically on row = 1, col = 10
    lcd.setCursor(10, 1);
    lcd.print(scoreNum);

    // Writes time on row = 3, col = 3
    lcd.setCursor(3, 3);
    lcd.print("Time Left: ");
    // Writes time dynamically on row = 3, col = 14
    lcd.setCursor(14, 3);
    lcd.print("    ");
    lcd.setCursor(14, 3);
    lcd.print((uint8_t)(pacman_config::GAME_TIME - currTime));
  }

}

/**
* @brief Initialize LCD display
*/
void initUI()
{
  lcd.init();

  // Reset display
  lcd.clear();
  lcd.backlight();
  lcd.setCursor(3, 1);

  // Print "Insert 2 Coins"
  lcd.print(stateNames[Insert2CoinsIndex].c_str());
}

/**
* @brief Initialize sensor ojects
*/
void initSensors()
{
  // Initialize and write XSHUT Pin to HIGH
  Arduino_h::pinMode(pacman_config::tofSensor.SENSOR_XSHUT_PIN, OUTPUT);
  Arduino_h::digitalWrite(pacman_config::tofSensor.SENSOR_XSHUT_PIN, HIGH);
  
  // Initialize tofSensor
  leftSensor->setTimeout(pacman_config::tofSensor.TIMEOUT);
  while (!leftSensor->init())
  {
      Serial.println("Failed to detect and initialize sensor!");
      Arduino_h::delay(pacman_config::DELAY_TIME);
  }

  // Start reading continuously
  leftSensor->startContinuous();
}

/**
* @brief Function-based State Machine using Enum and stateNames objects
*/
void gamePlay()
{
  // Read joystick and coin acceptor pins
  int notClicked = Arduino_h::digitalRead(pacman_config::joyStick.SW_PIN); 
  int noCoin = Arduino_h::digitalRead(pacman_config::coinSlot.TRIGGER_PIN); 

  // Transition to Insert1Coin
  if ( !noCoin &&  stateIndex == Insert2CoinsIndex )
  {
    stateIndex = Insert1CoinIndex;
    delay(pacman_config::DELAY_TIME);
    lcd.clear();
    lcd.setCursor(3, 1);
    lcd.print("Insert 1 Coin");
  }
  
  // Transition to Start Game
  if ( !noCoin && stateIndex == Insert1CoinIndex )
  {
    stateIndex = PressToStartIndex;
    delay(pacman_config::DELAY_TIME);
    lcd.clear();
    lcd.setCursor(3, 1);
    lcd.print("Press to Start!");
  }

  // Transition to Play Game
  if ( !notClicked && stateIndex == PressToStartIndex )
  {
    stateIndex = ScoreIndex;
    delay(pacman_config::DELAY_TIME);
    lcd.clear();
    lcd.setCursor(3, 1);
    lcd.print(F("Score: "));
    startTime = second();
  }

  // Transition to Reset Game
  if ( stateIndex == ScoreIndex && currTime == pacman_config::GAME_TIME )
  {
    
    setColor( leds, NUM_LEDS, CRGB::Black );

    // Turn on all trampledOver lights to Red
    for ( int i = 0; i < NUM_LEDS; i++ )
    {
      if ( isTrampledOver[i] )
      {
        leds[i] = CRGB::Red;
      }
    }
    FastLED.show();
    delay(pacman_config::DELAY_TIME * 3);

    // Write score
    lcd.clear();
    lcd.setCursor(3,1);
    lcd.print(F("Your Score: "));
    lcd.setCursor(15, 1);
    lcd.print(scoreNum);
    delay(pacman_config::DELAY_TIME);

    // Write "Restting Game..."
    lcd.setCursor(1, 3); 
    lcd.print(F("Resetting Game..."));
    delay(pacman_config::DELAY_TIME);

    // Restting game
    lcd.clear();
    lcd.backlight();
    lcd.setCursor(3, 1);
    lcd.print(F("Insert 2 Coins"));
    initFastLED();
    scoreNum = 0;
    currTime = 0;
    stateIndex = Insert2CoinsIndex;
  };

};

/**
* @brief Initializes LED Array
*/
void initFastLED()
{
  // Creation on Led Array
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  
  // Set all Leds to Black and boolean array to false
  for (int i = 0; i < NUM_LEDS; i++)
  {
    leds[i] = CRGB::Black;
    isTrampledOver[i] = false;
  }
  FastLED.show();
}

/**
* @brief Set every LED that has not been collected to one color
* @param ledsPointer GRGB* array 
* @param n Number of LEDs in the array
* @param color CRGB color
*/
void setColor(CRGB* ledsPointer, int n, CRGB color)
{
  for (int i = 0; i < n; i++)
  {
    if ( !isTrampledOver[i] )
    {
        *(ledsPointer + i) = color;
    }
  }
}

/**
* @brief Set every odd-indexed LED that has not been collected to a new color
* @param ledsPointer GRGB* array 
* @param n Number of LEDs in the array
* @param color CRGB color
*/
void setEveryOtherColor(CRGB* ledsPointer, int n, CRGB color)
{
  for (int i = 0; i < n; i++)
  {
    if ( !isTrampledOver[i] && i % 2 != 0 )
    {
      *(ledsPointer + i) = color;
    }
  } 
}

/**
* @brief Turns on FastLED-based timer
* @param sec A integer that defines which color to set and if tehy are blinking
*/
void startLED(int sec)
{
  if ( sec <= pacman_config::GAME_TIME / 2 ) // If under 30 seconds since FastLED lit up
  {
    setColor(leds, NUM_LEDS, CRGB::SkyBlue);
    FastLED.show();
  }
  else if ( sec > NUM_LEDS / 2 && sec < pacman_config::GAME_TIME ) // If between 30 sec and 60 sec
  {
    if ( sec % 2 == 0 )
    {
      setColor(leds, NUM_LEDS, CRGB::Black);
    }
    else
    {
      setEveryOtherColor(leds, NUM_LEDS, CRGB::Blue);
    }
    FastLED.show();
  }
  else if ( sec > pacman_config::GAME_TIME ) // When over a minute
  {
    setColor(leds, NUM_LEDS, CRGB::BlueViolet);
    FastLED.show();
  }
}

/**
* @brief Map distances read by distance objects to leds
*
* Converts each sensor's distance into an LED index along its path, turns
* that LED green, and marks it collected. Reaching the middle of the "H"
* also lights the crossbar LEDs.
*/
void mapDistanceToLed()
{
  uint8_t ledOfInterestLeft = (int)Arduino_h::map(leftSensor->readRangeContinuousMillimeters(), 0, pacman_config::tofSensor.MAX_SENSOR_RANGE, 0, pacman_config::MAX_LEFT_LED_ID);
  leds[ledOfInterestLeft] = CRGB::Green;
  isTrampledOver[ledOfInterestLeft] = true;

  if ( ledOfInterestLeft == pacman_config::MAX_LEFT_LED_ID / 2 )
  {
    for (int i = 25; i < 36;  i++)
    {
      leds[i] = CRGB::Green;
    }
  }
  
  uint8_t rightSesnorReading = rightSensor.read() > pacman_config::ultrasonicSensor.MAX_SENSOR_RANGE ? pacman_config::ultrasonicSensor.MAX_SENSOR_RANGE : rightSensor.read();
  int ledOfInterestRight = (int)Arduino_h::map(rightSesnorReading, 0, pacman_config::ultrasonicSensor.MAX_SENSOR_RANGE, NUM_LEDS, NUM_LEDS / 2);
  leds[ledOfInterestRight] = CRGB::Green;
  isTrampledOver[ledOfInterestRight] = true;
  if ( ledOfInterestRight == 58 )
  {
    for (int i = 36; i < 45; i++)
    {
      leds[i] = CRGB::Green;
    }
  }

  FastLED.show();

}

/**
* @brief Updates scoreNum
* @return Number of Green LEDs
*/
int updateScore()
{
  uint8_t tmpScore = 0;
  for ( auto i : leds ) { if ( i == CRGB::Green ) tmpScore++; }
  if ( scoreNum != tmpScore ) scoreNum = tmpScore;
  return scoreNum;
}