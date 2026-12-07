#pragma once

#include <vector>

#include "model/Card.h"

/**
 * @brief Factory for creating a standard deck of playing cards.
 */
class DeckFactory {
    DeckFactory() = default;

public:
    /**
     * @brief Creates a standard 52-card deck containing every rank and suit combination.
     *
     * @return A vector of Card objects representing a complete standard deck.
     */
    static std::vector<Card> createDeck();
};
