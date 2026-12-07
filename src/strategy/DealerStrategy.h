#pragma once
#include "Strategy.h"

/**
 * @brief Implements the dealer's mandatory blackjack playing rules.
 */
class DealerStrategy : public Strategy {
public:
    /**
     * @brief Determines the dealer's next move based on hand value.
     * @param dealerUpCard Unused by the dealer strategy.
     * @param playerHand Dealer's current hand.
     * @param canSplit Unused; the dealer cannot split.
     * @return HIT on totals below 17 or soft 17; STAY otherwise.
     */
    [[nodiscard]] Move::EMove determineMove(const Card &dealerUpCard, const Hand &playerHand,
                                            bool canSplit = false) const override;
};
