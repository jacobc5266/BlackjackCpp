//
// Created by Jacob Candelaria on 9/29/26.
//
#pragma once
#include <string>
#include <map>
#include <vector>

#include "Hand.h"
#include "Shoe.h"
#include "strategy/Strategy.h"


class Round;

class Turn {
    inline static int nextId {0};
    const std::string turnId;
    const std::string playerId;
    const std::string gameId;
    const std::string roundId;
    Shoe& shoe;
    const Strategy& strategy;
    std::vector<Hand> hands;
    std::map<std::string, std::vector<std::string>> moveMap;
    bool turnComplete {false};
    bool dealerTurn {false};

    void initializeHand();
    void processMovesForHand(Hand& hand, const Card& dealerUpCard, std::vector<Hand>& newHands, const Round& round);

    std::string generateNextId();

public:
    Turn(
        const std::string& playerId,
        const std::string& gameId,
        const std::string& roundId,
        Shoe& shoe,
        const Strategy& strategy,
        bool dealerTurn = false
    );

    void dealCard();
    void processMovesForTurn(const Card& dealerUpCard, const Round& round);
    [[nodiscard]] std::string getRoundId() const;
    [[nodiscard]] std::string getPlayerId() const;
    [[nodiscard]] std::string getGameId() const;
    [[nodiscard]] std::string getTurnId() const;
    [[nodiscard]] bool isTurnComplete() const;
    [[nodiscard]] bool isDealerTurn() const;
    std::vector<Hand>& getHands();
    [[nodiscard]] const std::map<std::string, std::vector<std::string>>& getMoveMap() const;

};

