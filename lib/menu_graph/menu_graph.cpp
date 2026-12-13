/**
 * @file menu_graph.cpp
 * @brief Implementation of MenuGraph.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#include <menu_graph.h> // #include "menu_graph.h"
#include <iostream>
#include <vector>

/**
 * Default constructor for Menu Graph
 */
MenuGraph::MenuGraph() {
    this->currentState = StateNode("Null State");
}

/**
 * Parametrized constructor for Menu Graph
 * 
 * @param initState initial state (StateNode) of Menu Graph
 */
MenuGraph::MenuGraph(StateNode initState) {
    this->currentState = initState;
}


/**
 * Accesses the current state (StateNode object).
 * 
 * @return current state of the Menu graph
 */
StateNode MenuGraph::getCurrentState() 
{
    return this->currentState;
}

/**
 * Adds edge from key StateNode to value StateNode based on Event.
 * 
 * @param key StateNode key to std::typeindex for map
 * @param event Event object for inner key for inner map
 * @param value StateNode value for value's inner map
 */
void MenuGraph::addEdge(StateNode key, Event event, StateNode value)
{
    // If currentState has not been initialized (Only default constructor used)
    if ((this->currentState).getName() == "Null State") 
    {
        this->currentState = key;
    }

    // Add mapping to adjacency map
    (this->adjacencyMap)[key.getName()][event] = value;
}

/**
 * Outputs adjacency list of graph
 */
void MenuGraph::printGraph()
{
    // Declare name values for enum since enum Event names can't be printed
    std::vector<std::string> enumNames = 
    {
        "TurnOn", // 0 in enum Event
        "InsertCoin", // 1 in enum Event
        "GoHome", // 2 in enum Event
        "HowPlay", // 3 in enum Event
        "StartGame" // 4 in enum Event
    };

    // Parse through adjacency map
    for (auto it = (this->adjacencyMap).begin(); it != (this->adjacencyMap).end(); it++)
    {
        std::cout << it->first << std::endl;

        // Parse through inner map
        for (auto it2 = (it->second).begin(); it2 != (it->second).end(); it2++)
        {
            std::cout << "\t\t[" << enumNames[it2->first] << "] ---> " << (it2->second).getName() << std::endl;
        }

    }
    
}

/**
 * Updates current state of Menu graph based on event.
 * 
 * @param event Event cause transition from one state to another
 * @return StateNode new state that Graph has transitioned to
 */
StateNode MenuGraph::transition(Event event)
{
    this->currentState = (this->adjacencyMap)[(this->currentState).getName()][event];
    return this->currentState;
}



