#pragma once
#include "Move.h"
#include "model/Card.h"
#include "model/Hand.h"

/**
 * @brief Base class for blackjack decision-making strategies.
 *
 * Defines move selection behavior and shared gameplay utilities.
 */
class Strategy {
public:
    /**
     * @brief Determines the appropriate move for a pair of matching cards.
     * @param dealerUpCard Dealer's visible card.
     * @param playerCard Card representing the pair's rank.
     * @return Selected move; defaults to STAY.
     */
    [[nodiscard]] virtual Move::EMove splitPairs(const Card &dealerUpCard, const Card &playerCard) const {
        return Move::EMove::STAY;
    }

    /**
     * @brief Determines the appropriate move for a soft hand.
     * @param dealerUpCard Dealer's visible card.
     * @param playerHand Hand being evaluated.
     * @return Selected move; defaults to STAY.
     */
    [[nodiscard]] virtual Move::EMove softTotals(const Card &dealerUpCard, const Hand &playerHand) const {
        return Move::EMove::STAY;
    }

    /**
     * @brief Determines the appropriate move for a hard hand.
     * @param dealerUpCard Dealer's visible card.
     * @param playerHand Hand being evaluated.
     * @return Selected move; defaults to STAY.
     */
    [[nodiscard]] virtual Move::EMove hardTotals(const Card &dealerUpCard, const Hand &playerHand) const {
        return Move::EMove::STAY;
    }

    /**
     * @brief Allows polymorphic destruction of derived strategies.
     */
    virtual ~Strategy() = default;

    /**
     * @brief Determines the next move for a player's hand.
     * @param dealerUpCard Dealer's visible card.
     * @param playerHand Hand being played.
     * @param canSplit Whether further splitting is permitted.
     * @return Selected move; defaults to STAY.
     */
    [[nodiscard]] virtual Move::EMove determineMove(const Card &dealerUpCard, const Hand &playerHand,
                                                    const bool canSplit) const {
        return Move::EMove::STAY;
    }

    /**
     * @brief Determines whether a hand contains at least one ace.
     * @param playerHand Hand to evaluate.
     */
    static bool handContainsAce(const Hand &playerHand) {
        for (const Card &card: playerHand.getCards()) {
            if (card.getRank() == Card::Rank::ACE) {
                return true;
            }
        }
        return false;
    }

    /**
     * @brief Determines whether a hand is eligible to double down.
     * @param hand Hand to evaluate.
     * @return True if the hand contains exactly two cards and has not been split.
     */
    static bool canDoubleDown(const Hand &hand) {
        return hand.getCards().size() == 2 && !hand.isFromSplit();
    }

    /**
     * @brief Indicates whether the strategy represents a live player.
     * @return False by default.
     */
    [[nodiscard]] virtual bool isLivePlayer() const {
        return false;
    }
};
