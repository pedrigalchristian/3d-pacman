#include <Arduino.h> // boilerplate include files
#include <StandardCplusplus.h>

#include <pacman_config.h> // contains all config variables
// #include <menu_graph.h>
// #include <state_node.h>
// #include <event.h>
#include <string>

#include  <LiquidCrystal_I2C.h> // LCD Display external library
#include <FastLED.h>
#include <Ultrasonic.h>
#include <TimeLib.h>
#include <VL53L0X.h>


// Global Declarations
#define DELAY_TIME 2000
#define TRIG_PIN 12
#define ECHO_PIN 13
#define DATA_PIN 3 // for LED (pacman_config::ledDisplay.DATA_PIN is incompatible with FastLED)
#define NUM_LEDS 71 // for LED
#define SENSOR_XSHUT_PIN 5
#define MAX_LEFT_SENSOR_RANGE 235 // 270
#define MAX_RIGHT_SENSOR_RANGE 40
#define MAX_LEFT_LED_ID 24
#define X_PIN_OUT 10
#define Y_PIN_OUT 11
#define GAME_TIME 45

//#define printOut(str, var, dlim) \
//    Serial.print(str); \
//    Serial.print(var); \
//    Serial.print(dlim)


// StateNode insert2Coins("Insert 2 Coins"); // for UI
// MenuGraph menu(insert2Coins); // for UI
enum StateIndex
{
  Insert2CoinsIndex = 0,
  Insert1CoinIndex = 1,
  PressToStartIndex = 2,
  ScoreIndex = 4,
  ResetIndex = 5
};

std::string stateNames[] = 
{
  "Insert 2 Coins",
  "Insert 1 Coin",
  "Press to Start!",
  "Score"
};
int stateIndex = 0;

LiquidCrystal_I2C lcd = LiquidCrystal_I2C(pacman_config::lcdDisplay.ADDRESS, 20, 4); // for UI
Ultrasonic rightSensor(TRIG_PIN, ECHO_PIN);
CRGB leds[NUM_LEDS];// for LED
bool isTrampledOver[NUM_LEDS];
VL53L0X* leftSensor = new VL53L0X();
uint8_t scoreNum;
uint8_t prevScoreNum;
uint8_t currTime = 0;
uint8_t prevTime = 0;

// Player UI display
void initUI();
void gamePlay();

// LED display
void initFastLED();
void setColor(CRGB* ledsPointer, int n, CRGB color);
void setEveryOtherColor(CRGB* ledsPointer, int n, CRGB color);
void startLED(int sec);

// Sensors
void mapDistanceToLed();

// Score Update
int updateScore();
void initSensors();

void setup()
{
    Serial.begin(115200);
    Wire.begin();
    initUI();
    initSensors();
    initFastLED();
}

void loop()
{

  gamePlay();
  if (stateIndex == ScoreIndex)// (menu.getCurrentState().getName() == "Score: ") // If current state name is "SCORE : <scoreNum>"
  { 
    
    mapDistanceToLed();
    updateScore();
    currTime = (second() - prevTime) % 60;
    if ( currTime >= 60 ){
      currTime = GAME_TIME;
    }
    

    startLED(currTime);
    
    
    
    // std::cout << "Score: " << scoreNum << std::endl;
    lcd.setCursor(3,1);
    lcd.print(F("Score: "));
    lcd.setCursor(10, 1);
    lcd.print(scoreNum);

    lcd.setCursor(3, 3);
    lcd.print("Time Left: ");
    lcd.setCursor(14, 3);
    lcd.print("    ");
    lcd.setCursor(14, 3);
    lcd.print((uint8_t)(GAME_TIME - currTime));
    
  }

}


void initUI()
{
  pinMode(pacman_config::joyStick.SW_PIN, INPUT);
  pinMode(pacman_config::coinSlot.TRIGGER_PIN, INPUT);

  // StateNode insert1Coin("Insert 1 Coin");
  // StateNode startGame("Press to Start!");
  // StateNode score("Score: ");

  // menu.addEdge(insert2Coins, InsertCoinEvent, insert1Coin);
  // menu.addEdge(insert1Coin, InsertCoinEvent, startGame);
  // menu.addEdge(startGame, PlayEvent, score);
  // menu.addEdge(score, ResetGame, insert2Coins);

  scoreNum = 0;

  lcd.init();
  lcd.clear();

  lcd.backlight();
  // std::string currrentState = menu.getCurrentState().getName();
  lcd.setCursor(3, 1);
  lcd.print(stateNames[Insert2CoinsIndex].c_str());
}

void initSensors()
{
  
  (SENSOR_XSHUT_PIN, OUTPUT);
  digitalWrite(SENSOR_XSHUT_PIN, HIGH);
  leftSensor->setTimeout(500);
  while (!leftSensor->init())
  {
      Serial.println("Failed to detect and initialize sensor!");
      delay(2000);
  }
  leftSensor->startContinuous();
}


void gamePlay()
{
  int notClicked = digitalRead(pacman_config::joyStick.SW_PIN); // default is 0
  int noCoin = digitalRead(pacman_config::coinSlot.TRIGGER_PIN); // default is 0

  // lcd.backlight();
  // std::string currrentState = menu.getCurrentState().getName();
  // lcd.setCursor(3, 1);
  // lcd.print(currrentState.c_str());

  //Serial.println(noCoin);
  // std::cout <<  "noCoin: " << noCoin << std::endl;

 if (!noCoin &&  stateIndex == Insert2CoinsIndex)// (!noCoin && menu.getCurrentState().getName() == "Insert 2 Coins"))
  {
    //::cout << "Coin detected" << std::endl;
    // menu.transition(InsertCoinEvent);
    stateIndex = Insert1CoinIndex;
    delay(DELAY_TIME);
    lcd.clear();
    lcd.setCursor(3, 1);
    lcd.print("Insert 1 Coin");
  }
   if (!noCoin && stateIndex == Insert1CoinIndex) // (!noCoin && menu.getCurrentState().getName() == "Insert 1 Coin"))
  {
    //::cout << "Coin detected" << std::endl;
    // menu.transition(InsertCoinEvent);
    stateIndex = PressToStartIndex;
    delay(DELAY_TIME);
    lcd.clear();
    lcd.setCursor(3, 1);
    lcd.print("Press to Start!");
  }

  if (!notClicked && stateIndex == PressToStartIndex)// (!notClicked && menu.getCurrentState().getName() == "Press to Start!") // If clicked 
  {
    // std::cout << "Starting gameplay" << std::endl;
    // menu.transition(PlayEvent);
    stateIndex = ScoreIndex;
    delay(DELAY_TIME);
    lcd.clear();
    lcd.setCursor(3, 1);
    lcd.print(F("Score: "));
    prevTime = second();
  }

  if (stateIndex == ScoreIndex && currTime == GAME_TIME)// (menu.getCurrentState().getName() == "Score: " && currTime == 30)
  {
    
    setColor(leds, NUM_LEDS, CRGB::Black);

    for ( int i = 0; i < NUM_LEDS ; i++)
    {
      if (isTrampledOver[i])
      {
        leds[i] = CRGB::Red;
      }
    }
    FastLED.show();

    delay(DELAY_TIME * 3);
    lcd.clear();
    lcd.setCursor(3,1);
    lcd.print(F("Your Score: "));
    lcd.setCursor(15, 1);
    lcd.print(scoreNum);
    delay(DELAY_TIME);
    lcd.setCursor(1, 3); 
    lcd.print(F("Resetting Game..."));

    //menu.transition(ResetGame);
    lcd.clear();

    lcd.backlight();
    lcd.setCursor(3, 1);

    lcd.print(F("Insert 2 Coins"));
    initFastLED();
    scoreNum = 0;
    currTime = 0;
    stateIndex = Insert2CoinsIndex;
    
    // std::stringstream ss;
    // ss << scoreNum;
    // std::string scoreNumStr = ss.str();

    // std::cout << "New Score: " << scoreNumStr << std::endl;
    
  };

};

//////////////////////////////////////////////////////////////////////

void initFastLED()
{
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  // FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);
  for (int i = 0; i < NUM_LEDS; i++)
  {
    leds[i] = CRGB::Black;
    isTrampledOver[i] = false;
  }
  FastLED.show();
}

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


void setEveryOtherColor(CRGB* ledsPointer, int n, CRGB color)
{
  for (int i = 0; i < n; i++)
  {
    if ( !isTrampledOver[i] )
    {
      if (i % 2 != 0) // every odd index
        {
          *(ledsPointer + i) = color;
        }
    }

  } 
}


// Turns on FastLED. Color is based on a second timer (delays loop by a second)
void startLED(int sec)
{
  //printOut("sec: ", sec, "\n");
  if (sec <= GAME_TIME / 2) // If under 30 seconds since FastLED lit up
  {
    setColor(leds, NUM_LEDS, CRGB::SkyBlue);
    FastLED.show();
  }
  else if (sec > GAME_TIME / 2 && sec < GAME_TIME) // If between 30 sec and 60 sec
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
  else if (sec > GAME_TIME) // When over a minute
  {
    setColor(leds, NUM_LEDS, CRGB::BlueViolet);
    FastLED.show();
  }
}

//////////////////////////////////////////////////////////////////////


void mapDistanceToLed()
{
  
  // For left sensor
 uint8_t ledOfInterestLeft = (int)Arduino_h::map(leftSensor->readRangeContinuousMillimeters(), 0, MAX_LEFT_SENSOR_RANGE, 0, MAX_LEFT_LED_ID);
 leds[ledOfInterestLeft] = CRGB::Green;
 isTrampledOver[ledOfInterestLeft] = true;

 if ( ledOfInterestLeft == MAX_LEFT_LED_ID / 2 )
 {
   // Turn on horizontal lights on the left
   for (int i = 25; i < 36;  i++)
   {
     leds[i] = CRGB::Green;
   }
 }

  
  uint8_t rightSesnorReading = rightSensor.read() > MAX_RIGHT_SENSOR_RANGE ? MAX_RIGHT_SENSOR_RANGE : rightSensor.read();
  //std::cout << "Ultrasonic sensor: " << rightSesnorReading << "\t";

  int ledOfInterestRight = (int)Arduino_h::map(rightSesnorReading, 0, MAX_RIGHT_SENSOR_RANGE, NUM_LEDS, NUM_LEDS / 2);
    //std::cout << "led " << ledOfInterestRight << std::endl;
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

int updateScore()
{
  uint8_t tmpScore = 0;
  for ( auto i : leds )
  {
    if (i == CRGB::Green) tmpScore++;
  }
  //Serial.println(tmpScore);
  if (scoreNum != tmpScore) 
  {
    scoreNum = tmpScore;
  }

  return scoreNum;
}