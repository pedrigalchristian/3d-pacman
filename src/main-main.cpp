#include <Arduino.h>
#include <StandardCplusplus.h>
#include <vector>
#include <map>
#include <menu_graph.h>
#include <state_node.h>

void setup()
{
    // Create states
    StateNode offMenu("Off Menu State");
    StateNode acceptCoin1("Accept Coin 1 State");
    StateNode acceptCoin2("Accept Coin 2 State");
    StateNode homeMenu("Home Menu State");
    StateNode howPlay("How To Play State");
    StateNode startGame("Start Game State");

    // Create menu
    MenuGraph playerUI(offMenu);
    playerUI.addEdge(offMenu, TurnOn, acceptCoin1);
    playerUI.addEdge(acceptCoin1, InsertCoin, acceptCoin2);
    playerUI.addEdge(acceptCoin2, InsertCoin, homeMenu);
    playerUI.addEdge(homeMenu, HowPlay, howPlay);
    playerUI.addEdge(homeMenu, StartGame, startGame);
    playerUI.addEdge(howPlay, GoHome, homeMenu);
    // playerUI.printGraph();
    
}

void loop()
{
    
}