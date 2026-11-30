//
// Created by Jacob Candelaria on 10/11/26.
//
#pragma once
#include <string>
#include <optional>
#include <vector>

#include "Player.h"
#include "Shoe.h"
#include "Card.h"

class Round {
    inline static int nextId {0};
    std::string roundId;
    std::string gameId;
    int roundNumber {0};
    Shoe& shoe;
    std::vector<Player>& players;
    std::optional<Card> dealerUpCard;
    bool allTurnsComplete {false};

    void dealCards() const;
    void initializeTurns() const;
    void initializeRound();
    std::string generateNextId();

public:
    Round(
        const std::string& gameId,
        int roundNumber,
        Shoe& shoe,
        std::vector<Player>& players
    );

    void processTurns();
    [[nodiscard]] bool isDealerBlackjack() const;
    [[nodiscard]] bool isDealerBust() const;
    [[nodiscard]] std::string getRoundId() const;
    [[nodiscard]] std::string getGameId() const;
    [[nodiscard]] int getRoundNumber() const;
    [[nodiscard]] bool isAllTurnsComplete() const;
    Shoe& getShoe();
    std::vector<Player>& getPlayers() const;

    [[nodiscard]] const Card& getDealerUpCard() const;


};


