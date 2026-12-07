#pragma once
#include "Strategy.h"

/**
 * @brief Implements interactive gameplay for a human player.
 */
class LivePlayerStrategy : public Strategy {
public:
    /**
     * @brief Prompts the player to select a move based on available actions.
     * @param dealerUpCard Unused by the live player strategy.
     * @param playerHand Hand used to determine available actions.
     * @param canSplit Whether further splitting is permitted.
     * @return The move selected by the player.
     * @throws std::logic_error If an unexpected move is received.
     */
    [[nodiscard]] Move::EMove determineMove(const Card &dealerUpCard, const Hand &playerHand,
                                            bool canSplit) const override;

    /**
     * @brief Identifies this strategy as representing a live player.
     * @return Always true.
     */
    bool isLivePlayer() const override;
};
