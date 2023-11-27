#include <vector>
#include "state.h"

class MenuContext
{
    private:
        State state;
        std::vector<State> states;
    public:
        MenuContext(State state);
        MenuContext(State state, std::vector<State> states);
        State getState();
        std::vector<State> getStates();
        void addState(State state);
        State transition(Event event);
};
