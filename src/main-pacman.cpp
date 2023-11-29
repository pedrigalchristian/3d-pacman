#include <Arduino.h>
#include <iostream>
#include <vector>

#include <pacman_config.h>


//include libraries here
#include <pacman.h>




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
};

void loop()
{
    for (int i = pacman_config::pwmLimits.ANALOG_MIN/2; i < pacman_config::pwmLimits.ANALOG_MAX; i++)
    {
        x = i;
        pacmans[0]->move(i, 0);
        std::cout << "Direction: :" << pacmans[0]->getDirection() << "\t";
        std::cout << "speedA: :" << pacmans[0]->getSpeedA() << "\t";
        std::cout << "inAOne: :" << pacmans[0]->getinAOneValue() << "\t";
        std::cout << "inATwo: :" << pacmans[0]->getinATwoValue() << "\t";
        std::cout << "speedB: :" << pacmans[0]->getSpeedB() << "\t";
        std::cout << "inBOne: :" << pacmans[0]->getinBOneValue() << "\t";
        std::cout << "inBTwo: :" << pacmans[0]->getinBTwoValue() << "\t";

        Arduino_h::delay(10);
        std::cout << "x: " << x << std::endl; 

        
    }   

    for (int i = pacman_config::pwmLimits.ANALOG_MIN; i > pacman_config::pwmLimits.ANALOG_MAX/2; i--)
    {
        x = i;
        pacmans[0]->move(i, 0);
        std::cout << "Direction: :" << pacmans[0]->getDirection() << "\t";
        std::cout << "speedA: :" << pacmans[0]->getSpeedA() << "\t";
        std::cout << "inAOne: :" << pacmans[0]->getinAOneValue() << "\t";
        std::cout << "inATwo: :" << pacmans[0]->getinATwoValue() << "\t";
        std::cout << "speedB: :" << pacmans[0]->getSpeedB() << "\t";
        std::cout << "inBOne: :" << pacmans[0]->getinBOneValue() << "\t";
        std::cout << "inBTwo: :" << pacmans[0]->getinBTwoValue() << "\t";


        Arduino_h::delay(10);
        std::cout << "x: " << x << std::endl; 
    }   



};