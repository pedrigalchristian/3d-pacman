#pragma once
#ifndef MENU_GRAPH
#define MENU_GRAPH
#include <StandardCplusplus.h>
#include <state_node.h>
#include <event.h> // #include "event.h"
#include <map>

class MenuGraph 
{
    private:
        StateNode currentState;
        std::map<std::string, std::map<Event, StateNode>> adjacencyMap;
    public:
        MenuGraph();
        MenuGraph(StateNode initState);
        StateNode getCurrentState();
        void addEdge(StateNode key, Event event, StateNode value);
        void printGraph();
        StateNode transition(Event event);
};

#endif