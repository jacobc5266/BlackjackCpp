//
// Created by Jacob Candelaria on 11/27/26.
//

#include "LivePlayerStrategy.h"

#include "utils/GameIO.h"


Move::EMove LivePlayerStrategy::determineMove(const Card &dealerUpCard, const Hand &playerHand,
                                              const bool canSplit) const {
    const auto &cards = playerHand.getCards();
    const bool canDouble = canDoubleDown(playerHand);
    const bool canSplitHand = canSplit &&
                              cards.size() == 2 &&
                              cards.front().getRank() == cards.back().getRank();

    switch (GameIO::promptPlayerMove(canDouble, canSplitHand)) {
        case 'h':
            return Move::EMove::HIT;
        case 's':
            return Move::EMove::STAY;
        case 'd':
            return Move::EMove::DOUBLE_DOWN;
        case 'p':
            return Move::EMove::SPLIT;
        default:
            throw std::logic_error("Unexpected player move");
    }
}

bool LivePlayerStrategy::isLivePlayer() const {
    return true;
}
