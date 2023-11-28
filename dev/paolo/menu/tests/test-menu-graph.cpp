#include <iostream>
#include <assert.h>
#include "state-node.h"
#include "menu-graph.h"
#include <typeindex> // used as key for std::map
#include <typeinfo> // uses typeid() function for hashing
#include <map>

int main() {

    std::cout << "****** Testing StateNode class ******" << std::endl;
    
    // Testing StateNode(), StateNode(std::string name), getName()
    // setName(std::string newName) functions
    StateNode stateNode1;
    std::cout << "StateNode(): Pass" << std::endl;
    StateNode stateNode2("State Node 2");
    std::cout << "StateNode(std::string name): Pass" << std::endl;
    stateNode1.setName("State Node 1");
    std::cout << "setName(std::string newName): Pass" << std::endl;
    assert(stateNode1.getName() == "State Node 1");
    assert(stateNode2.getName() == "State Node 2");
    std::cout << "getName(): Pass" << std::endl;

    // Testing overloaded == and != operators
    StateNode anotherStateNode1("State Node 1");
    assert(stateNode1 == anotherStateNode1);
    std::map<std::type_index, std::string> testMap;
    testMap[typeid(stateNode2)] = "State Node 2 Value!";
    if (testMap.find(typeid(stateNode2)) != testMap.end())
    {
        std::cout << "StateNode object is a hashable object through type_index and typeid!" << std::endl;
    }
    std::cout << "Overloaded == operator: Pass" << std::endl;
    assert(stateNode1 != stateNode2);
    std::cout << "Overloaded != operator: Pass" << std::endl;

    ///////////////////////////////////////////////////////////////////////////////

    std::cout << "****** Testing MenuGraph class ******" << std::endl;
    
    // Testing MenuGraph(StateNode initState), getCurrentState() 
    MenuGraph menu1(stateNode1);
    std::cout << "MenuGraph(StateNode initState): Pass" << std::endl;
    assert(menu1.getCurrentState().getName() == "State Node 1");
    std::cout << "getCurrentState(): Pass" << std::endl;
    
    // Testing addEdge, printGraph()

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
    std::cout << "addEdge(StateNode key, Event event, StateNode value): Pass" << std::endl;

    playerUI.printGraph();
    std::cout << "printGraph(): Pass" << std::endl;

    // Testing transition
    playerUI.transition(TurnOn);
    assert(playerUI.getCurrentState().getName()=="Accept Coin 1 State");

    playerUI.transition(InsertCoin);
    assert(playerUI.getCurrentState().getName()=="Accept Coin 2 State");

    playerUI.transition(InsertCoin);
    assert(playerUI.getCurrentState().getName()=="Home Menu State");

    playerUI.transition(HowPlay);
    assert(playerUI.getCurrentState().getName()=="How To Play State");

    playerUI.transition(GoHome);
    assert(playerUI.getCurrentState().getName()=="Home Menu State");

    playerUI.transition(StartGame);
    assert(playerUI.getCurrentState().getName()=="Start Game State");

    std::cout << "transition(): Pass" << std::endl;

    return 0;
}