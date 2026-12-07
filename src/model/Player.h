#pragma once
#include <string>
#include <vector>

#include "Turn.h"
#include "strategy/Strategy.h"

/**
 * @brief Represents a participant in a blackjack game.
 *
 * Maintains seat information, a decision-making strategy, and turn history.
 */
class Player {
    inline static int nextId{0};
    std::string playerId;
    std::string gameId;
    int seatNumber{0};
    bool lastSeat{false};
    bool dealer{false};
    const Strategy &strategy;
    std::vector<Turn> turns;

    /**
     * @brief Generates a sequential player identifier prefixed with P.
     */
    static std::string generateNextId();

public:
    /**
     * @brief Constructs a player with an assigned seat and strategy.
     * @param gameId Associated game identifier.
     * @param seatNumber Assigned seat number.
     * @param strategy Strategy used to determine gameplay decisions.
     * @param lastSeat Whether the player occupies the last player seat.
     * @param dealer Whether the player represents the dealer.
     */
    Player(
        const std::string &gameId,
        int seatNumber,
        const Strategy &strategy,
        bool lastSeat = false,
        bool dealer = false
    );

    /**
     * @brief Creates and records a turn for the specified round.
     * @param roundId Associated round identifier.
     * @param shoe Shared shoe used during gameplay.
     */
    void createNewTurn(const std::string &roundId, Shoe &shoe);

    /**
     * @brief Returns a mutable reference to the most recent turn.
     * @pre At least one turn has been created.
     */
    Turn &getLastTurn();

    /**
     * @brief Returns the player's unique identifier.
     */
    [[nodiscard]] std::string getPlayerId() const;

    /**
     * @brief Returns the associated game identifier.
     */
    [[nodiscard]] std::string getGameId() const;

    /**
     * @brief Returns the player's assigned seat number.
     */
    [[nodiscard]] int getSeatNumber() const;

    /**
     * @brief Indicates whether the player occupies the last player seat.
     */
    [[nodiscard]] bool isLastSeat() const;

    /**
     * @brief Updates whether the player occupies the last player seat.
     * @param lastSeat_ New last-seat status.
     */
    void setLastSeat(bool lastSeat_);

    /**
     * @brief Indicates whether the player represents the dealer.
     */
    [[nodiscard]] bool isDealer() const;

    /**
     * @brief Returns a const reference to the player's assigned strategy.
     */
    [[nodiscard]] const Strategy &getStrategy() const;

    /**
     * @brief Returns a copy of the player's turn history.
     */
    std::vector<Turn> getTurns();
};
