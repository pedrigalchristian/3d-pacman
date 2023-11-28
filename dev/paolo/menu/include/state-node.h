#pragma once
#include <string>

class StateNode 
{
    private:
        std::string name;
    public:
        StateNode();
        StateNode(std::string name);
        std::string getName();
        void setName(std::string newName);
        bool operator==(const StateNode& rhs);
        bool operator!=(const StateNode& rhs);
};