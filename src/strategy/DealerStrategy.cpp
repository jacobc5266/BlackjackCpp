//
// Created by Jacob Candelaria on 9/26/26.
//

#include "DealerStrategy.h"

Move::EMove DealerStrategy::determineMove(const Card &dealerUpCard, const Hand &playerHand, const bool canSplit) const {
    auto move {Move::EMove::STAY};
    const int dealerHandValue = playerHand.getFinalHandValue();

    // Dealer must hit on soft 17
    if (dealerHandValue < 17 || (dealerHandValue == 17 && playerHand.isSoft())) {
        return Move::EMove::HIT;
    }
    return Move::EMove::STAY;
}
