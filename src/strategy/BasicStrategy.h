#pragma once
#include "Strategy.h"

/**
 * @brief Implements basic blackjack strategy for automated players.
 *
 * Determines moves based on the player's hand and the dealer's upcard.
 */
class BasicStrategy : public Strategy {
public:
    /**
     * @brief Evaluates whether a pair should be split.
     * @param dealerUpCard Dealer's visible card.
     * @param playerCard Card representing the pair's rank.
     * @return SPLIT or DONT_SPLIT.
     */
    [[nodiscard]] Move::EMove splitPairs(const Card &dealerUpCard, const Card &playerCard) const override;

    /**
     * @brief Determines the appropriate move for a soft hand.
     * @param dealerUpCard Dealer's visible card.
     * @param playerHand Soft hand being evaluated.
     * @return STAY, HIT, or DOUBLE_DOWN.
     */
    [[nodiscard]] Move::EMove softTotals(const Card &dealerUpCard, const Hand &playerHand) const override;

    /**
     * @brief Determines the appropriate move for a hard hand.
     * @param dealerUpCard Dealer's visible card.
     * @param playerHand Hard hand being evaluated.
     * @return STAY, HIT, or DOUBLE_DOWN.
     */
    [[nodiscard]] Move::EMove hardTotals(const Card &dealerUpCard, const Hand &playerHand) const override;

    /**
     * @brief Evaluates pair splitting before applying soft or hard total strategy.
     * @param dealerUpCard Dealer's visible card.
     * @param playerHand Hand being evaluated.
     * @param canSplit Whether further splitting is permitted.
     * @return Selected move.
     */
    [[nodiscard]] Move::EMove
    determineMove(const Card &dealerUpCard, const Hand &playerHand, bool canSplit) const override;
};
