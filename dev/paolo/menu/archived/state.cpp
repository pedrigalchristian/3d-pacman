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
 * Adds/sets event mapping (Event is key, string name of State is value) to state's events hash table member
 * @param event event key for events hash table member
 * @param state state for state's name value for events hash table member
 */
void State::setEvent(Event event, State state) 
{ 
    this->events[event] = state.getName(); 
}


/**
 * Adds/sets event mapping (Event is key, string name of State is value) to state's events hash table member
 * @param event event key for events hash table member
 * @param stateName state's name value for events hash table member
 */
void State::setEvent(Event event, std::string stateName) 
{ 
    this->events[event] = stateName; 
}


/**
 * Handles the transition to the next State when a certain event happens
 * @param event name of event
 * @return string of next State after transition
 */
std::string State::handle(Event event) 
{ 
    try 
    {
        if ((this->events).find(event) == (this->events).end()) // key not found
        {
            throw 1;
        }
        return (this->events)[event];
    }
    catch (int error) 
    {
        std::cout << "Error: Invalid Event for " << this->name << std::endl;
        return NULL;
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
