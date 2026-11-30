//
// Created by Jacob Candelaria on 9/17/26.
//
#pragma once
#include <string>
#include <vector>

#include "Turn.h"
#include "strategy/Strategy.h"

class Player {
    inline static int nextId {0};
    std::string playerId;
    std::string gameId;
    int seatNumber {0};
    bool lastSeat {false};
    bool dealer {false};
    const Strategy& strategy;
    std::vector<Turn> turns;

    std::string generateNextId();

public:
    Player(
        const std::string &gameId,
        int seatNumber,
        const Strategy& strategy,
        bool lastSeat = false,
        bool dealer = false
    );

    void createNewTurn(const std::string& roundId, Shoe& shoe);
    Turn& getLastTurn();
    [[nodiscard]] std::string getPlayerId() const;
    [[nodiscard]] std::string getGameId() const;
    [[nodiscard]] int getSeatNumber() const;
    [[nodiscard]] bool isLastSeat() const;
    void setLastSeat(bool lastSeat_);
    [[nodiscard]] bool isDealer() const;
    [[nodiscard]] const Strategy& getStrategy() const;
    std::vector<Turn> getTurns();

};
