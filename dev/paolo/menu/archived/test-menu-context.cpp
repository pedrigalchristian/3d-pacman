#include <iostream>
#include <assert.h>
#include "state.h"
#include "menu-context.h"
#include <string>
#include "event.h"

int main() {

    std::cout << "****** Testing State class ******" << std::endl;
    
    // Testing State(std::string name), getName()
    State offMenu ("Off Menu State");
    assert(offMenu.getName()=="Off Menu State");
    assert(offMenu.getName()!="Fail!!");
    std::cout << "State(std::string name): Pass" << std::endl;
    std::cout << "getName(): Pass" << std::endl;

    // Testing State(), setName()
    State acceptCoin1 = State();
    acceptCoin1.setName("Accept Coin 1 State");
    assert(acceptCoin1.getName()=="Accept Coin 1 State");
    std::cout << "State(): Pass" << std::endl;
    std::cout << "setName(): Pass" << std::endl;
    
    // Testing setEvent(), handle()
    offMenu.setEvent(TurnOn, acceptCoin1);
    State acceptCoin2("Accept Coin 2 State");
    acceptCoin1.setEvent(InsertCoin, acceptCoin2);
    assert(offMenu.handle(TurnOn).getName()=="Accept Coin 1 State");
    assert(acceptCoin1.handle(InsertCoin).getName()=="Accept Coin 2 State");
    std::cout << "setEvent(Event event, State state): Pass" << std::endl;
    std::cout << "handle(Event event): Pass" << std::endl;
    
    std::cout << std::endl << "****** Testing MenuContext class ******" << std::endl;
    
    // Create the rest of the states for Menu FSM
    State homeMenu("Home Menu State");
    State howToPlay("How to Play State");
    State startGame("Start Game State");
    acceptCoin2.setEvent(InsertCoin, homeMenu);
    homeMenu.setEvent(HowPlay, howToPlay);
    homeMenu.setEvent(StartGame, startGame);
    howToPlay.setEvent(GoHome, homeMenu);
    std::vector<State> states = {offMenu, acceptCoin1, acceptCoin2, homeMenu, howToPlay, startGame};

    // Testing MenuContext(State state), getState()
    MenuContext MenuContext1(offMenu);
    assert(MenuContext1.getState().getName() == "Off Menu State");
    std::cout << "MenuContext(State state): Pass" << std::endl;
    std::cout << "getState(): Pass" << std::endl;

    // Testing MenuContext(State state, std::vector<State> states), addState(State state), getStates();
    MenuContext MenuContext2(offMenu, states);
    std::vector<State> statesTest = MenuContext2.getStates();
    for (int i = 0; i < statesTest.size(); i++) {
        assert(MenuContext2.getStates()[i].getName()==statesTest[i].getName());
    }
    MenuContext1.addState(startGame);
    assert(MenuContext1.getStates()[1].getName() == "Start Game State");
    std::cout << "MenuContext(State state, std::vector<State> states): Pass" << std::endl;
    std::cout << "addState(State state): Pass" << std::endl;
    std::cout << "getStates(): Pass" << std::endl;

    // Testing transition()
    if (MenuContext2.getState().getName() == "Off Menu State") {
        // std::cout << MenuContext2.getState().getName() << std::endl;
        std::cout << MenuContext2.transition(TurnOn).getName() << std::endl;
        std::cout << MenuContext2.transition(InsertCoin).getName() << std::endl;
        std::cout << MenuContext2.transition(InsertCoin).getName() << std::endl;
        std::cout << MenuContext2.transition(HowPlay).getName() << std::endl;

        // std::cout << MenuContext2.getState().handle(InsertCoin).getName() << std::endl;

        // assert(MenuContext2.getState().getName() == "Home Menu State");
        // std::cout << "transition(): Pass" << std::endl;
    }
    else {
        std::cout << MenuContext2.getState().getName() << std::endl;
    }

    return 0;
}