#pragma once
#include "model/Game.h"

/**
 * @brief Coordinates game configuration and gameplay execution.
 */
class GameController {
    /**
     * @brief Prompts for game settings and constructs a configured Game instance.
     */
    static Game configureGame();

    /**
     * @brief Processes successive rounds until the user stops or an exception occurs.
     * @param game Game instance being played.
     */
    static void playGame(Game &game);

public:
    /**
     * @brief Starts the blackjack application by configuring and running a game.
     */
    static void run();
};
