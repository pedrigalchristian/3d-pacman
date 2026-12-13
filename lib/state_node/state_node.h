/**
 * @file state_node.h
 * @brief A named state in the menu state machine.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once
#ifndef STATE_NODE
#define STATE_NODE
#include <StandardCplusplus.h>
#include <string>

/**
 * @brief A vertex of MenuGraph, identified (and compared) by its name.
 */
class StateNode
{
    private:
        std::string name; ///< Display name; also the node's identity.
    public:
        StateNode();
        StateNode(std::string name);
        std::string getName();
        void setName(std::string newName);
        bool operator==(const StateNode& rhs);
        bool operator!=(const StateNode& rhs);
};

#endif
