//
// Created by Jacob Candelaria on 11/23/26.
//
#pragma once
#include "strategy/Move.h"

struct TwoCardHandValues {
    int card1Index;
    int card2Index;
    int dealerUpCardIndex;
    Move::EMove move;
};

struct ThreeCardHandValues {
    int card1Index;
    int card2Index;
    int card3Index;
    int dealerUpCardIndex;
    Move::EMove move;
};

