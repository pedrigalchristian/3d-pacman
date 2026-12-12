/**
 * @file main-menu_display.cpp
 * @brief Prototype of the coin-and-start menu on the LCD
 *        (PlatformIO env: menu_display).
 *
 * Uses MenuGraph to move from "Insert 2 Coins" to "Insert 1 Coin" to
 * "Press to Start!" to "Play!" as coins are inserted and the joystick button
 * is pressed.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#include <Arduino.h> // boilerplate include files
#include <StandardCplusplus.h>
#include <serstream>



#include  <LiquidCrystal_I2C.h> // LCD Display external library
#include <pacman_config.h> // contains all config variables
#include <TimeLib.h>
#include <state_node.h>
#include <menu_graph.h>
#include <event.h>

namespace std // boilerplate code
{
  ohserialstream cout(Serial);
}

LiquidCrystal_I2C lcd = LiquidCrystal_I2C(pacman_config::lcdDisplay.ADDRESS, 20, 4); // Initialize 20x4 Display
#define DELAY_TIME 2000

StateNode insert2Coins("Insert 2 Coins");
MenuGraph menu(insert2Coins);


/**
 * @brief Configure the joystick and coin pins, build the menu graph, and
 *        start the LCD.
 */
void setup()
{
    Serial.begin(115200);

    // Initializing pins as either (digital/binary) INPUT, (analog 0 to 255) INPUT_PULLUP, or (digital/binary) OUTPUT
    pinMode(pacman_config::joyStick.SW_PIN, INPUT);
    pinMode(pacman_config::joyStick.X_PIN, INPUT_PULLUP);
    pinMode(pacman_config::joyStick.Y_PIN, INPUT_PULLUP);
    pinMode(pacman_config::coinSlot.TRIGGER_PIN, INPUT);

    StateNode insert1Coin("Insert 1 Coin");
    StateNode startGame("Press to Start!");
    StateNode play("Play!");

    menu.addEdge(insert2Coins, InsertCoinEvent, insert1Coin);
    menu.addEdge(insert1Coin, InsertCoinEvent, startGame);
    menu.addEdge(startGame, PlayEvent, play);

    lcd.init();

}

/**
 * @brief Show the current menu state and advance it on a coin or button
 *        press.
 */
void loop()
{

    int x = analogRead(pacman_config::joyStick.X_PIN); // returns a value between 0 and 255?
    int y = analogRead(pacman_config::joyStick.Y_PIN); // returns a value between 0 and 255?
    int notClicked = digitalRead(pacman_config::joyStick.SW_PIN); // returns a value between 0 and 1?
    int noCoin = digitalRead(pacman_config::coinSlot.TRIGGER_PIN);

    lcd.backlight();

    std::string currrentState = menu.getCurrentState().getName();
    lcd.setCursor(3, 1);
    lcd.print(currrentState.c_str());

    if (!notClicked && menu.getCurrentState().getName() == "Press to Start!")
    {
        menu.transition(PlayEvent);
        delay(DELAY_TIME);
        lcd.clear();
    }

    if (!noCoin && (menu.getCurrentState().getName() == "Insert 2 Coins" || menu.getCurrentState().getName() == "Insert 1 Coin"))
    {
        menu.transition(InsertCoinEvent);
        delay(DELAY_TIME);
        lcd.clear();
    }

    // if (y < pacman_config::joyStick.UP_OR_LEFT_THRES)
    // {
    //     // delay(DELAY_TIME);
    //     lcd.clear();
    //     lcd.setCursor(3, 0);
    //     lcd.print("Move up!");
    // }
    // else if (y > pacman_config::joyStick.DOWN_OR_RIGHT_THRES)
    // {
    //     // delay(DELAY_TIME);
    //     lcd.clear();
    //     lcd.setCursor(3, 0);
    //     lcd.print("Move down!");
    // }
    
    // if (x < pacman_config::joyStick.UP_OR_LEFT_THRES)
    // {
    //     // delay(DELAY_TIME);
    //     lcd.clear();
    //     lcd.setCursor(3, 0);
    //     lcd.print("Move left!");
    // }
    // else if (x > pacman_config::joyStick.DOWN_OR_RIGHT_THRES)
    // {
    //     // delay(DELAY_TIME);
    //     lcd.clear();
    //     lcd.setCursor(3, 0);
    //     lcd.print("Move right!");
    // }

    // if (!notClicked) // If clicked
    // {
    //     // delay(DELAY_TIME);
    //     lcd.clear();
    //     lcd.setCursor(3, 0);
    //     lcd.print("Clicked!");   
    // }
    
}

