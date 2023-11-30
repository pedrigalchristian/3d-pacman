#include <Arduino.h>

#include <StandardCplusplus.h>
#include <serstream>

#include <vector>
#include <map>
#include <menu_graph.h>
#include <state_node.h>
#include <event.h>


#include <pacman_config.h>

namespace std
{
    ohserialstream cout(Serial);
}

void setup()
{
    // Create states
    StateNode offMenu("Off Menu State");
    StateNode acceptCoin1("Accept Coin 1 State");
    StateNode acceptCoin2("Accept Coin 2 State");
    StateNode homeMenu("Home Menu State");
    StateNode howPlay("How To Play State");
    StateNode startGame("Start Game State");

    /*
    // Create menu
    MenuGraph playerUI(offMenu);
    playerUI.addEdge(offMenu, TurnOn, acceptCoin1);
    playerUI.addEdge(acceptCoin1, InsertCoinEvent, acceptCoin2);
    playerUI.addEdge(acceptCoin2, InsertCoin, homeMenu);
    playerUI.addEdge(homeMenu, HowPlay, howPlay);
    playerUI.addEdge(homeMenu, StartGame, startGame);
    playerUI.addEdge(howPlay, GoHome, homeMenu);
    */
    // playerUI.printGraph();
    
    Serial.begin(115200);

    Serial.println(pacman_config::playerOne.PWM_B_PIN);
    // std::cout << "Hello, world." << std::endl;
    
    // std::cout << "Hi this include the string/vector" << std::endl;
    std::cout << pacman_config::pwmLimits.ANALOG_MAX << std::endl;
    std::cout << pacman_config::playerOne.IN1_A_PIN << std::endl;

    std::string myNameIs = "Christian";

    std::cout << F("Hi my name is ") << myNameIs << std::endl;
}

void loop()
{
    
}