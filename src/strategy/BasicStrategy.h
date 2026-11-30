//
// Created by Jacob Candelaria on 10/3/26.
//
#pragma once
#include "Strategy.h"


class BasicStrategy : public Strategy {
public:
    [[nodiscard]] Move::EMove splitPairs(const Card& dealerUpCard, const Card& playerCard) const override;

    [[nodiscard]] Move::EMove softTotals(const Card& dealerUpCard, const Hand& playerHand) const override;

    [[nodiscard]] Move::EMove hardTotals(const Card& dealerUpCard, const Hand& playerHand) const override;

    [[nodiscard]] Move::EMove determineMove(const Card& dealerUpCard, const Hand& playerHand, bool canSplit) const override;

};


