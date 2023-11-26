#pragma once // To prevent compiling more than once
#include "event.h"
#include <string>
#include <map>

class State
{
    private:
        std::map<Event, State> events;
        std::string name;
    public:
        State();
        State(std::string name);
        void setEvent(Event event, State state);
        State handle(Event event);
        std::string getName();
        void setName(std::string name);
};