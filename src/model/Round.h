#pragma once
#include <string>
#include <optional>
#include <vector>

#include "Player.h"
#include "Shoe.h"
#include "Card.h"

/**
 * @brief Manages a single round of blackjack.
 *
 * Initializes turns, deals cards, processes gameplay, and displays results.
 */
class Round {
    inline static int nextId{0};
    std::string roundId;
    std::string gameId;
    int roundNumber{0};
    Shoe &shoe;
    std::vector<Player> &players;
    std::optional<Card> dealerUpCard;
    bool allTurnsComplete{false};

    /**
     * @brief Deals two cards to each participant in alternating order.
     */
    void dealCards() const;

    /**
     * @brief Creates a new turn for each player and the dealer.
     */
    void initializeTurns() const;

    /**
     * @brief Initializes turns, deals initial cards, and records the dealer's upcard.
     * @throws CutCardReachedException If the shoe has reached the cut card.
     */
    void initializeRound();

    /**
     * @brief Generates a sequential round identifier prefixed with R.
     */
    static std::string generateNextId();

public:
    /**
     * @brief Constructs and initializes a new round of blackjack.
     * @param gameId Associated game identifier.
     * @param roundNumber Sequential round number within the game.
     * @param shoe Shared shoe used during gameplay.
     * @param players Participating players, with the dealer last.
     * @throws CutCardReachedException If the shoe has reached the cut card.
     */
    Round(
        const std::string &gameId,
        int roundNumber,
        Shoe &shoe,
        std::vector<Player> &players
    );

    /**
     * @brief Processes participant turns and displays round results.
     *
     * Ends the round immediately if the dealer has blackjack.
     */
    void processTurns();

    /**
     * @brief Indicates whether the dealer has a natural blackjack.
     */
    [[nodiscard]] bool isDealerBlackjack() const;

    /**
     * @brief Indicates whether the dealer's final hand value exceeds 21.
     */
    [[nodiscard]] bool isDealerBust() const;

    /**
     * @brief Returns the round's unique identifier.
     */
    [[nodiscard]] std::string getRoundId() const;

    /**
     * @brief Returns the associated game identifier.
     */
    [[nodiscard]] std::string getGameId() const;

    /**
     * @brief Returns the sequential round number within the game.
     */
    [[nodiscard]] int getRoundNumber() const;

    /**
     * @brief Indicates whether the round has completed.
     */
    [[nodiscard]] bool isAllTurnsComplete() const;

    /**
     * @brief Returns a mutable reference to the shared shoe.
     */
    Shoe &getShoe();

    /**
     * @brief Returns a mutable reference to the participating players and dealer.
     */
    [[nodiscard]] std::vector<Player> &getPlayers() const;

    /**
     * @brief Returns a const reference to the dealer's first dealt card.
     */
    [[nodiscard]] const Card &getDealerUpCard() const;
};
