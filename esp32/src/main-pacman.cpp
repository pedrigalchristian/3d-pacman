#include <Arduino.h>
#include <iostream>
#include <vector>
#include <TimeLib.h>

#include <pacman_config.h>


//include libraries here
#include <pacman.h>

#define X_PIN 35
#define Y_PIN 34

#define print(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)

int sec = second();
int pollTime = 0;
int diff = 2;
int speed = 800;
enum direction : int { forward = 1, reverse = 0};
direction d =  forward;
direction prevd;
std::vector<Pacman*> pacmans;
int x, y = 0;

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