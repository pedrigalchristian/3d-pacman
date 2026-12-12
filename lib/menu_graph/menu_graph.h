/**
 * @file menu_graph.h
 * @brief Event-driven state machine for the game menu.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once
#ifndef MENU_GRAPH
#define MENU_GRAPH
#include <StandardCplusplus.h>
#include <state_node.h>
#include <event.h> // #include "event.h"
#include <map>

/**
 * @brief Directed graph of StateNode objects whose edges are labelled by Event.
 *
 * Calling transition() follows the edge for the given event out of the
 * current state.
 */
class MenuGraph
{
    private:
        StateNode currentState; ///< The state the menu is in now.
        /// Outer key: state name. Inner map: event -> next state.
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
