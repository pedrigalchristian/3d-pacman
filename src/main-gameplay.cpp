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
#include <TimeLib.h>
#include <map>
#include <vector>
//#include <Adafruit_VL53L0X.h>

namespace std // boilerplate code
{
  ohserialstream cout(Serial);
}

// Global Declarations
#define DELAY_TIME 2000
#define TRIG_PIN 12
#define ECHO_PIN 13
#define DATA_PIN 3 // for LED (pacman_config::ledDisplay.DATA_PIN is incompatible with FastLED)
#define NUM_LEDS 71 // for LED
#define SENSOR_XSHUT_PIN 5
#define MAX_LEFT_SENSOR_RANGE 290
#define MAX_RIGHT_SENSOR_RANGE 40
#define MAX_LEFT_LED_ID 24
#define X_PIN_OUT 10
#define Y_PIN_OUT 11

#define printOut(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)



StateNode insert2Coins("Insert 2 Coins"); // for UI
MenuGraph menu(insert2Coins); // for UI
LiquidCrystal_I2C lcd = LiquidCrystal_I2C(pacman_config::lcdDisplay.ADDRESS, 20, 4); // for UI
Ultrasonic rightSensor(TRIG_PIN, ECHO_PIN);
//Adafruit_VL53L0X leftSensor;
CRGB leds[NUM_LEDS];// for LED
std::map<int, CRGB> openLeds[71];
std::map<int, CRGB> closedLeds[71];
signed short sec; // for LED
int scoreNum;
int16_t prevScoreNum;
int currTime = 0;
int prevTime = 0;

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
void startLED(int sec);

// Sensors
void mapDistanceToLed();

// Score Update
int updateScore();


void setup()
{
    Serial.begin(115200);
    initUI();
    initSensors();
    initFastLED();
}

void loop()
{

  gamePlay();
  if (menu.getCurrentState().getName().at(0) == 'S') // If current state name is "SCORE : <scoreNum>"
  { 
    
    // mapDistanceToLed();
    // updateScore();
    currTime = second() - prevTime;

    startLED(currTime);
    
    // std::cout << "Score: " << scoreNum << std::endl;
    lcd.setCursor(3,1);
    lcd.print(F("Score: "));
    lcd.setCursor(10,1);
    lcd.print(scoreNum);
    
    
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
  pinMode(X_PIN_OUT, OUTPUT);
  pinMode(Y_PIN_OUT, OUTPUT);

  digitalWrite(X_PIN_OUT, LOW);
  digitalWrite(Y_PIN_OUT, LOW);

  StateNode insert1Coin("Insert 1 Coin");
  StateNode startGame("Press to Start!");
  StateNode score("SCORE: 0");

  menu.addEdge(insert2Coins, InsertCoinEvent, insert1Coin);
  menu.addEdge(insert1Coin, InsertCoinEvent, startGame);
  menu.addEdge(startGame, PlayEvent, score);

  scoreNum = 0;

  lcd.init();
  lcd.clear();

  lcd.backlight();
  std::string currrentState = menu.getCurrentState().getName();
  lcd.setCursor(3, 1);
  lcd.print(currrentState.c_str());
}

void initSensors()
{
  
  (SENSOR_XSHUT_PIN, OUTPUT);
  digitalWrite(SENSOR_XSHUT_PIN, HIGH);
  //leftSensor.begin();
}


void gamePlay()
{
  int x = analogRead(pacman_config::joyStick.X_PIN); // returns a value between 0 and 255
  int y = analogRead(pacman_config::joyStick.Y_PIN); // returns a value between 0 and 255
  

  analogWrite(X_PIN_OUT, x); // Write joystick values to other pins for car
  analogWrite(Y_PIN_OUT, y); // Write joystick values to other pins for car
  

  int notClicked = digitalRead(pacman_config::joyStick.SW_PIN); // default is 0
  int noCoin = digitalRead(pacman_config::coinSlot.TRIGGER_PIN); // default is 0

  // lcd.backlight();
  // std::string currrentState = menu.getCurrentState().getName();
  // lcd.setCursor(3, 1);
  // lcd.print(currrentState.c_str());

  //Serial.println(noCoin);
  // std::cout <<  "noCoin: " << noCoin << std::endl;

 if (!noCoin && (menu.getCurrentState().getName() == "Insert 2 Coins" || menu.getCurrentState().getName() == "Insert 1 Coin"))
  {
    //::cout << "Coin detected" << std::endl;
    menu.transition(InsertCoinEvent);
    delay(DELAY_TIME);
    lcd.clear();
    std::string currrentState = menu.getCurrentState().getName();
    lcd.setCursor(3, 1);
    lcd.print(currrentState.c_str());
  }

  if (!notClicked && menu.getCurrentState().getName() == "Press to Start!") // If clicked 
  {
    // std::cout << "Starting gameplay" << std::endl;
    menu.transition(PlayEvent);
    delay(DELAY_TIME);
    lcd.clear();
    std::string currrentState = menu.getCurrentState().getName();
    lcd.setCursor(3, 1);
    lcd.print(currrentState.c_str());
    prevTime = second();
  }

 

  if (!notClicked && menu.getCurrentState().getName().at(0) == 'S')
  {
    

    
    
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
  for (int i = 0; i < NUM_LEDS; i++)
  {
    leds[0] = CRGB::Black;
  }
  FastLED.show();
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
void startLED(int sec)
{
  std::cout << sec << std::endl;

  if (sec <= 15) // If under 30 seconds since FastLED lit up
  {
    allowOneSec();
    setColor(leds, NUM_LEDS, CRGB::Green);
    FastLED.show();
  }
  else if (sec > 15 && sec < 30) // If between 30 sec and 60 sec
  {
    setEveryOtherColor(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
    allowHalfSec();

    setColor(leds, NUM_LEDS, CRGB::Yellow);
    FastLED.show();
    allowHalfSec();

  }
  else if (sec >30) // When over a minute
  {
    setColor(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
    allowOneSec();
  }
}

//////////////////////////////////////////////////////////////////////


void mapDistanceToLed()
{
  /*
  // For left sensor
  int ledOfInterestLeft = (int)Arduino_h::map(leftSensor.readRange(), 0, MAX_LEFT_SENSOR_RANGE, 0, MAX_LEFT_LED_ID);
  leds[ledOfInterestLeft] = CRGB::White;

  if ( ledOfInterestLeft == MAX_LEFT_LED_ID / 2 )
  {
    // Turn on horizontal lights on the left
    for (int i = 25; i < 36;  i++)
    {
      leds[i] = CRGB::White;
    }
  }
  */
  
  int rightSesnorReading = rightSensor.read() > MAX_RIGHT_SENSOR_RANGE ? MAX_RIGHT_SENSOR_RANGE : rightSensor.read();
  //std::cout << "Ultrasonic sensor: " << rightSesnorReading << "\t";

  int ledOfInterestRight = (int)Arduino_h::map(rightSesnorReading, 0, MAX_RIGHT_SENSOR_RANGE, NUM_LEDS, NUM_LEDS / 2);
    //std::cout << "led " << ledOfInterestRight << std::endl;
  leds[ledOfInterestRight] = CRGB::White;
  if ( ledOfInterestRight == 58 )
  {
    for (int i = 36; i < 45; i++)
    {
      leds[i] = CRGB::White;
    }
  }

  FastLED.show();
  

}

int updateScore()
{
  int tmpScore = 0;
  for ( auto i : leds )
  {
    if (i == CRGB::White) tmpScore++;
  }
  Serial.println(tmpScore);
  if (scoreNum != tmpScore) 
  {
    scoreNum = tmpScore;
  }

  return scoreNum;
}