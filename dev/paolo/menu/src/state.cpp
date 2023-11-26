#include "state.h"
#include <iostream>
#include <memory> // for unique_ptr

/**
 * Default constructor for State class
 */
State::State() 
{ 
    this->name = "";
}


/**
 * Parametrized constructor for State class
 * @param name (string) name of state
 */
State::State(std::string name) 
{ 
    this->name = name; 
}

/**
 * Adds/sets event mapping (Event is key, State is value) to state's events hash table member
 * @param event name of event key for events hash table member
 * @param state name of state value for events hash table member
 */
void State::setEvent(Event event, State state) 
{ 
    (this->events)[event] = state; 
}

/**
 * Handles the transition to the next State when a certain event happens
 * @param event name of event
 * @return next State after transition
 */
State State::handle(Event event) 
{ 
    try {
        if ((this->events).find(event) == (this->events).end()) // key not found
        {
            throw event;
        }
        return (this->events)[event];
    }
    catch (Event errorEvent) {
        std::cout << "Error: " << errorEvent << " DNE for " << this->name << " event." << std::endl;
        return *this; // Since I can't return a "NULL State" object
    }
}

/**
 * Gets the name of the state
 * @return name of the state
 */
std::string State::getName() 
{ 
    return this->name;
}

/**
 * Changes the name of the state
 * @param name
 */
void State::setName(std::string name) 
{ 
    this->name = name; 
}
