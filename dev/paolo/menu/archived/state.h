#pragma once // To prevent compiling more than once
#include "event.h"
#include <string>
#include <map>

class State
{
    private:
        std::map<Event, std::string> events; // value is string name of State
        std::string name;
    public:
        State();
        State(std::string name);
        void setEvent(Event event, State state);
        void setEvent(Event event, std::string stateName);
        std::string handle(Event event); // main accessor for map member variable 
        std::string getName();
        void setName(std::string name);
};