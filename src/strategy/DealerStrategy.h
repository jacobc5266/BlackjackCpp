//
// Created by Jacob Candelaria on 9/26/26.
//
#pragma once
#include "Strategy.h"


class DealerStrategy : public Strategy {

public:
    [[nodiscard]] Move::EMove determineMove(const Card &dealerUpCard, const Hand &playerHand, bool canSplit = false) const  override;
};



