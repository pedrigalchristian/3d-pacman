/**
 * @file main-pacman.cpp
 * @brief Motor bench test for the Pacman car (PlatformIO env: pacman).
 *
 * Drives the car straight forward, then straight back, switching direction
 * every two seconds, to check the motor wiring and driver without a
 * joystick or wireless link.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#include <Arduino.h>
#include <iostream>
#include <vector>
#include <TimeLib.h>

#include <pacman_config.h>


//include libraries here
#include <pacman.h>

#define X_PIN 35
#define Y_PIN 34

/// Print a label, a value, and a delimiter on one Serial line.
#define print(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)

// Polling timer: the direction flips every `diff` seconds.
int sec = second();
int pollTime = 0;
int diff = 2;
int speed = 800;
enum direction : int { forward = 1, reverse = 0};
direction d =  forward;
direction prevd;
std::vector<Pacman*> pacmans;
int x, y = 0;

/**
 * @brief Create the car from the playerOne pin map and set up the joystick pins.
 */
void setup()
{
    Serial.begin(115200);
    pacmans.push_back(new Pacman(pacman_config::playerOne.IN1_A_PIN,
                                 pacman_config::playerOne.IN2_A_PIN,
                                 pacman_config::playerOne.PWM_A_PIN,
                                 pacman_config::playerOne.IN1_B_PIN,
                                 pacman_config::playerOne.IN2_B_PIN,
                                 pacman_config::playerOne.PWM_B_PIN,
                                 pacman_config::playerOne.STANDBY_PIN
                                ));

    Arduino_h::pinMode(X_PIN, INPUT_PULLUP);
    Arduino_h::pinMode(Y_PIN, INPUT_PULLUP);

};

/**
 * @brief Every `diff` seconds, drive at `speed` and flip the direction.
 */
void loop()
{
    //x = Arduino_h::analogRead(X_PIN);
    //y = Arduino_h::analogRead(Y_PIN);
//
    //print("x :", x, "\t");
    //print("y :", y, "\t");
   //
    //print("mapped x :", x, "\t");
    //print("mapped y :", y, "\n");
    ////std::cout << "y: " << y << "\n";

    if (second() - pollTime >= diff)
    {
        print("speed: ", d*speed, "\n");
        pacmans[0]->move(0, d*speed);
        switch (d)
        {
            case  forward:
                d = reverse;
                break;
            case reverse:
                d =  forward;
                break;
        }
        pollTime = second();

    }
    

};