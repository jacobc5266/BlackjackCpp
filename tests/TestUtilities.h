//
// Created by Jacob Candelaria on 11/12/26.
//
#pragma once

#include <vector>

#include "model/Player.h"
#include "strategy/BasicStrategy.h"
#include "strategy/DealerStrategy.h"

class TestUtilities {
    static constexpr std::string GAME_ID = "G001";
    inline static const BasicStrategy basicStrategy{};
    inline static const DealerStrategy dealerStrategy{};
public:

    static std::vector<Player> getTestPlayers();
    static std::vector<Card> getTestCards();
    static Player getTestPlayer();

};

