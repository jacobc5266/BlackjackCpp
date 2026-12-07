#pragma once
#include <string>
#include <map>
#include <vector>

#include "Hand.h"
#include "Shoe.h"
#include "strategy/Strategy.h"

class Round;

/**
 * @brief Manages a participant's turn within a blackjack round.
 *
 * Processes strategy-driven moves, manages hands, and records move history.
 */
class Turn {
    inline static int nextId{0};
    const std::string turnId;
    const std::string playerId;
    const std::string gameId;
    const std::string roundId;
    Shoe &shoe;
    const Strategy &strategy;
    std::vector<Hand> hands;
    std::map<std::string, std::vector<std::string> > moveMap;
    bool turnComplete{false};
    bool dealerTurn{false};

    /**
     * @brief Creates an empty hand associated with this turn.
     */
    void initializeHand();

    /**
     * @brief Executes strategy-driven moves until the hand is complete.
     * @param hand Hand being played.
     * @param dealerUpCard Dealer's visible card.
     * @param newHands Collection of newly split hands.
     * @param round Current round used to display gameplay state.
     * @throws InvalidEnumOptionException If the strategy returns an invalid move.
     */
    void processMovesForHand(Hand &hand, const Card &dealerUpCard, std::vector<Hand> &newHands, const Round &round);

    /**
     * @brief Generates a sequential turn identifier prefixed with T.
     */
    static std::string generateNextId();

public:
    /**
     * @brief Constructs a turn and initializes its first hand.
     * @param playerId Associated player identifier.
     * @param gameId Associated game identifier.
     * @param roundId Associated round identifier.
     * @param shoe Shared shoe used to draw cards.
     * @param strategy Strategy used to determine moves.
     * @param dealerTurn Whether this is the dealer's turn.
     */
    Turn(
        const std::string &playerId,
        const std::string &gameId,
        const std::string &roundId,
        Shoe &shoe,
        const Strategy &strategy,
        bool dealerTurn = false
    );

    /**
     * @brief Draws a card from the shoe and adds it to the first hand.
     * @throws EmptyShoeException If no cards remain.
     */
    void dealCard();

    /**
     * @brief Processes all hands, including newly split hands, and completes the turn.
     * @param dealerUpCard Dealer's visible card.
     * @param round Current round used to display gameplay state.
     */
    void processMovesForTurn(const Card &dealerUpCard, const Round &round);

    /**
     * @brief Returns the associated round identifier.
     */
    [[nodiscard]] std::string getRoundId() const;

    /**
     * @brief Returns the associated player identifier.
     */
    [[nodiscard]] std::string getPlayerId() const;

    /**
     * @brief Returns the associated game identifier.
     */
    [[nodiscard]] std::string getGameId() const;

    /**
     * @brief Returns the turn's unique identifier.
     */
    [[nodiscard]] std::string getTurnId() const;

    /**
     * @brief Indicates whether all hands have been processed.
     */
    [[nodiscard]] bool isTurnComplete() const;

    /**
     * @brief Indicates whether this turn belongs to the dealer.
     */
    [[nodiscard]] bool isDealerTurn() const;

    /**
     * @brief Returns a mutable reference to the hands associated with this turn.
     */
    std::vector<Hand> &getHands();

    /**
     * @brief Returns the chronological move abbreviations grouped by hand identifier.
     */
    [[nodiscard]] const std::map<std::string, std::vector<std::string> > &getMoveMap() const;
};
