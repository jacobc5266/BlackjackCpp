//
// Created by Jacob Candelaria on 11/27/26.
//
#pragma once
#include "Strategy.h"


class LivePlayerStrategy : public Strategy {

public:
    [[nodiscard]] Move::EMove determineMove(const Card &dealerUpCard, const Hand &playerHand,
        bool canSplit) const override;

    bool isLivePlayer() const override;
};


