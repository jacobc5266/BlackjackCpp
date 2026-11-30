//
// Created by Jacob Candelaria on 10/3/26.
//
#pragma once

#include <vector>

#include "model/Card.h"


class DeckFactory {
    DeckFactory() = default;

public:
    static std::vector<Card> createDeck();
};
