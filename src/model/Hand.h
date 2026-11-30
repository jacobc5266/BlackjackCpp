//
// Created by Jacob Candelaria on 9/25/26.
//
#pragma once
#include <string>
#include <optional>
#include <vector>
#include "Card.h"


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

    void updateFinalHandValue();

    std::string generateNextId();

public:
    Hand(const std::string& gameId, const std::string& playerId, const std::string& turnId, const std::string& roundId);

    Hand(const std::string& gameId, const std::string& playerId, const std::string& turnId, const std::string& roundId,
         const Card& card);

    void addCard(const Card &card);

    Hand splitHand();

    [[nodiscard]] std::string getGameId() const;

    [[nodiscard]] std::string getPlayerId() const;

    [[nodiscard]] std::string getRoundId() const;

    [[nodiscard]] std::string getHandId() const;

    [[nodiscard]] bool isSoft() const;

    [[nodiscard]] bool isBlackjack() const;

    [[nodiscard]] bool isFromSplit() const;

    [[nodiscard]] static bool isBust(int handValue);

    [[nodiscard]] static bool isPush(const Hand& dealerHand, const Hand& playerHand);

    [[nodiscard]] static bool isPlayerWin(const Hand& dealerHand, const Hand& playerHand);

    [[nodiscard]] int getHandValue() const;

    [[nodiscard]] int getAltHandValue() const;

    [[nodiscard]] int getFinalHandValue() const;

    [[nodiscard]] std::vector<Card> getCards() const;

    void calculateHandValue();
};
