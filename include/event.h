/**
 * @file event.h
 * @brief Events that drive transitions in the menu state machine.
 *
 * Used as edge labels by MenuGraph: each (state, Event) pair maps to the next
 * StateNode.
 *
 * @author Christian Pedrigal (cpedrigal@scu.edu)
 */
#pragma once // To prevent compiling more than once
#include <StandardCplusplus.h>

/**
 * @brief User or game actions that can move the menu to a new state.
 */
enum Event {
    InsertCoinEvent = 0, ///< A coin was accepted by the coin slot.
    PlayEvent = 1,       ///< The player pressed start.
    ScoreEvent = 2,      ///< The game moved to the scoring screen.
    GoHome = 3,          ///< Return to the home menu.
    HowPlay = 4,         ///< Show the "how to play" screen.
    StartGame = 5,       ///< Begin a round.
    ResetGame = 6        ///< Reset the game back to its initial state.
};
