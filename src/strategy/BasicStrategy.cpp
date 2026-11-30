//
// Created by Jacob Candelaria on 10/3/26.
//

#include "BasicStrategy.h"

Move::EMove BasicStrategy::splitPairs(const Card &dealerUpCard, const Card &playerCard) const {
    auto move = Move::EMove::DONT_SPLIT;

    // Always split Aces & 8s
    if (playerCard.getRank() == Card::Rank::ACE || playerCard.getRank() == Card::Rank::EIGHT) {
        move = Move::EMove::SPLIT;
    }
    if (playerCard.getValue() == 9) {
        const bool dealerHasSevenTenAce = dealerUpCard.getValue() == 7 ||
                                          dealerUpCard.getValue() == 10 ||
                                          dealerUpCard.getRank() == Card::Rank::ACE;
        if (!dealerHasSevenTenAce) {
            move = Move::EMove::SPLIT;
        }
    }
    if (playerCard.getValue() == 7) {
        if (dealerUpCard.getValue() <= 7) {
            move = Move::EMove::SPLIT;
        }
    }
    if (playerCard.getValue() == 6) {
        if (dealerUpCard.getValue() >= 3 && dealerUpCard.getValue() <= 6) {
            move = Move::EMove::SPLIT;
        }
    }
    if (playerCard.getValue() == 2 || playerCard.getValue() == 3) {
        if (dealerUpCard.getValue() >= 4 && dealerUpCard.getValue() <= 7) {
            move = Move::EMove::SPLIT;
        }
    }

    return move;
}

Move::EMove BasicStrategy::softTotals(const Card &dealerUpCard, const Hand &playerHand) const {
    const int handValue = playerHand.getFinalHandValue();
    const int dealerUpCardValue = dealerUpCard.getValue();
    const bool canDouble = canDoubleDown(playerHand);

    auto move = Move::EMove::STAY;

    // Split Aces are allowed to draw only one card regardless of hand value
    if (playerHand.getCards().front().getRank() == Card::Rank::ACE && playerHand.isFromSplit()) {
        return move;
    }

    // Double Down on Soft 19 with Dealer 6, else stay for 19 & 20
    if (canDouble && handValue == 19 && dealerUpCardValue == 6) {
        move = Move::EMove::DOUBLE_DOWN;
    }

    if (handValue == 18) {
        if (dealerUpCardValue >= 9 && dealerUpCardValue <= 11) {
            move = Move::EMove::HIT;
        } else if (canDouble && dealerUpCardValue >= 2 && dealerUpCardValue <= 6) {
            move = Move::EMove::DOUBLE_DOWN;
        } else {
            move = Move::EMove::STAY;
        }
    }
    if (handValue >= 13 && handValue <= 17) {
        bool dealerUpCardValueBetween3And6Inclusive = dealerUpCardValue >= 3 && dealerUpCardValue <= 6;
        if (canDouble &&
            dealerUpCardValueBetween3And6Inclusive &&
            (handValue == 17 ||
             (handValue >= 15 && dealerUpCardValue >= 4) ||
             (handValue <= 14 && dealerUpCardValue >= 5))
        ) {
            move = Move::EMove::DOUBLE_DOWN;
        } else {
            move = Move::EMove::HIT;
        }
    }

    return move;
}

Move::EMove BasicStrategy::hardTotals(const Card &dealerUpCard, const Hand &playerHand) const {
    const int handValue = playerHand.getFinalHandValue();
    const int dealerUpCardValue = dealerUpCard.getValue();
    const bool canDouble = canDoubleDown(playerHand);

    auto move = Move::EMove::STAY;
    if (handValue == 10 || handValue == 11) {
        const bool dealerShowsTenOrAce = dealerUpCardValue == 10 || dealerUpCard.getRank() == Card::Rank::ACE;

        move = canDouble && !(handValue == 10 && dealerShowsTenOrAce)
                   ? Move::EMove::DOUBLE_DOWN
                   : Move::EMove::HIT;
    }

    if (handValue >= 17) {
        return Move::EMove::STAY;
    }

    if (handValue >= 13) {
        move = dealerUpCardValue >= 2 && dealerUpCardValue <= 6 ? Move::EMove::STAY : Move::EMove::HIT;
    }
    if (handValue == 12) {
        move = dealerUpCardValue >= 4 && dealerUpCardValue <= 6 ? Move::EMove::STAY : Move::EMove::HIT;
    }
    if (handValue == 9) {
        move = canDouble && dealerUpCardValue >= 3 && dealerUpCardValue <= 6 ? Move::EMove::DOUBLE_DOWN : Move::EMove::HIT;
    }
    if (handValue <= 8) {
        move = Move::EMove::HIT;
    }
    return move;
}

Move::EMove BasicStrategy::determineMove(const Card& dealerUpCard, const Hand& playerHand, const bool canSplit) const {
    auto cards = playerHand.getCards();

    // Hands can only split if there are two cards in hand & they have the same rank
    if (canSplit && cards.size() == 2 && cards.front().getRank() == cards.back().getRank()) {
        const auto move = splitPairs(dealerUpCard, cards.front());

        if (move == Move::EMove::SPLIT) {
            return move;
        }
    }

    if (playerHand.isSoft()) {
        return softTotals(dealerUpCard, playerHand);
    }

    return hardTotals(dealerUpCard, playerHand);
}


