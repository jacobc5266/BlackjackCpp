//
// Created by Jacob Candelaria on 9/25/26.
//
#pragma once
#include "Move.h"
#include "model/Card.h"
#include "model/Hand.h"


class Strategy {
public:
    [[nodiscard]] virtual Move::EMove splitPairs(const Card& dealerUpCard, const Card& playerCard) const {
        return Move::EMove::STAY;
    }

    [[nodiscard]] virtual Move::EMove softTotals(const Card& dealerUpCard, const Hand& playerHand) const {
        return Move::EMove::STAY;
    }

    [[nodiscard]] virtual Move::EMove hardTotals(const Card& dealerUpCard, const Hand& playerHand) const {
        return Move::EMove::STAY;
    }

    virtual ~Strategy() = default;

    [[nodiscard]] virtual Move::EMove determineMove(const Card& dealerUpCard, const Hand& playerHand, const bool canSplit) const {
        return Move::EMove::STAY;
    }

    static bool handContainsAce(const Hand& playerHand) {
        for (const Card& card: playerHand.getCards()) {
            if (card.getRank() == Card::Rank::ACE) {
                return true;
            }
        }
        return false;
    }

    static bool canDoubleDown(const Hand& hand) {
        return hand.getCards().size() == 2 && !hand.isFromSplit();
    }

    virtual bool isLivePlayer() const {
        return false;
    }
};
