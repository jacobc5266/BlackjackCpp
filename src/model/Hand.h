#pragma once
#include <string>
#include <vector>
#include "Card.h"

/**
 * @brief Represents a blackjack hand associated with a player's turn.
 *
 * Manages cards, calculates hand values, and evaluates hand outcomes.
 */
class Hand {
    inline static int nextId{0};
    const std::string gameId;
    const std::string playerId;
    const std::string turnId;
    const std::string roundId;
    const std::string handId;
    bool softHand{false};
    bool fromSplit{false};
    std::vector<Card> cards;
    int handValue{0};
    int altHandValue{0};
    int initialHandValue{0};
    int finalHandValue{0};

    /**
     * @brief Selects the highest non-busting hand value or the lowest bust value.
     */
    void updateFinalHandValue();

    /**
     * @brief Generates a sequential hand identifier prefixed with H.
     */
    static std::string generateNextId();

public:
    /**
     * @brief Constructs an empty hand associated with a player's turn.
     * @param gameId Associated game identifier.
     * @param playerId Associated player identifier.
     * @param turnId Associated turn identifier.
     * @param roundId Associated round identifier.
     */
    Hand(const std::string &gameId, const std::string &playerId, const std::string &turnId, const std::string &roundId);

    /**
     * @brief Constructs a split hand containing one card.
     * @param gameId Associated game identifier.
     * @param playerId Associated player identifier.
     * @param turnId Associated turn identifier.
     * @param roundId Associated round identifier.
     * @param card Initial card transferred from the original hand.
     */
    Hand(const std::string &gameId, const std::string &playerId, const std::string &turnId, const std::string &roundId,
         const Card &card);

    /**
     * @brief Adds a card and recalculates the hand's values.
     * @param card Card to add.
     */
    void addCard(const Card &card);

    /**
     * @brief Splits a pair into two hands and marks both as split hands.
     * @return A new hand containing the second card.
     * @throws InvalidSplitException If the hand does not contain exactly
     * two cards of matching rank.
     */
    Hand splitHand();

    /**
     * @brief Returns the associated game identifier.
     */
    [[nodiscard]] std::string getGameId() const;

    /**
     * @brief Returns the associated player identifier.
     */
    [[nodiscard]] std::string getPlayerId() const;

    /**
     * @brief Returns the associated round identifier.
     */
    [[nodiscard]] std::string getRoundId() const;

    /**
     * @brief Returns the hand's unique identifier.
     */
    [[nodiscard]] std::string getHandId() const;

    /**
     * @brief Indicates whether an ace is valued at 11 without busting.
     */
    [[nodiscard]] bool isSoft() const;

    /**
     * @brief Indicates whether an unsplit hand contains an ace and a ten-value card.
     */
    [[nodiscard]] bool isBlackjack() const;

    /**
     * @brief Indicates whether the hand originated from or underwent a split.
     */
    [[nodiscard]] bool isFromSplit() const;

    /**
     * @brief Determines whether a hand value exceeds 21.
     * @param handValue Hand value to evaluate.
     */
    [[nodiscard]] static bool isBust(int handValue);

    /**
     * @brief Determines whether the dealer and player hands result in a push.
     * @param dealerHand Dealer's hand.
     * @param playerHand Player's hand.
     * @return True if both have blackjack or matching non-busting values
     * without blackjack.
     */
    [[nodiscard]] static bool isPush(const Hand &dealerHand, const Hand &playerHand);

    /**
     * @brief Determines whether the player's hand defeats the dealer's hand.
     * @param dealerHand Dealer's hand.
     * @param playerHand Player's hand.
     * @return True if the player wins.
     */
    [[nodiscard]] static bool isPlayerWin(const Hand &dealerHand, const Hand &playerHand);

    /**
     * @brief Returns the hand value with all aces counted as 11.
     */
    [[nodiscard]] int getHandValue() const;

    /**
     * @brief Returns the hand value after reducing aces to 1 as needed.
     */
    [[nodiscard]] int getAltHandValue() const;

    /**
     * @brief Returns the selected hand value used to evaluate outcomes.
     */
    [[nodiscard]] int getFinalHandValue() const;

    /**
     * @brief Returns a copy of the cards in the hand.
     */
    [[nodiscard]] std::vector<Card> getCards() const;

    /**
     * @brief Recalculates primary, alternate, and final hand values
     * and determines whether the hand is soft.
     */
    void calculateHandValue();
};
