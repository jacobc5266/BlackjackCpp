//
// Created by Jacob Candelaria on 11/29/26.
//
#pragma once
#include "model/Game.h"

class GameController {
    static Game configureGame();
    static void playGame(Game& game);

public:
    void run();
};


