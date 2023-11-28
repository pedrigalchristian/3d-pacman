#include "menu-context.h"

/**
 * Constructor for Menu FSM (inital state param only)
 * @param state initial state of Menu FSM
 */
MenuContext::MenuContext(State state) 
{
    this->state = state;
    (this->states).push_back(state);
}

/**
 * Constructor for Menu FSM (inital state and vector of all states)
 * @param state initial state of Menu finite state machine
 * @param states all states of Menu FSM
 */
MenuContext::MenuContext(State state, std::vector<State> states) {
    this->state = state;
    this->states = states;
}

/**
 * Retrieves the current state of the Menu FSM
 * @return current state
 */
State MenuContext::getState() 
{
    return this->state;
}

/**
 * Retrieves the array of all the states of the Menu FSM
 * @return array of states
 */
std::vector<State> MenuContext::getStates() {
    return this->states;
}


/**
 * Adds another state to the Menu FSM
 * @param state state to add to FSM
 */
void MenuContext::addState(State state) 
{
    (this->states).push_back(state);
}

/**
 * Adds another state to the Menu FSM
 * @param state state to add to FSM
 */
State MenuContext::transition(Event event) 
{
    State newState = (this->state).handle(event);
    this->state = newState;
    return newState;
}