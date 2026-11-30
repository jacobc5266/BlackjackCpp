//
// Created by Jacob Candelaria on 9/17/26.
//
#pragma once
#include "Card.h"
#include <vector>
#include <random>


class Shoe {
    int numDecks {1};
    std::vector<Card> shoe;
    int shoePenetrationValue {0};
    std::mt19937 gen;

    [[nodiscard]] std::vector<Card> populateShoe() const;
    void calculateShoePenetrationValue();
    void shuffle();

public :
    explicit Shoe(int numDecks = 1);
    Card drawCard();
    [[nodiscard]] bool isCutCardReached() const;
    [[nodiscard]] bool isEmpty() const;
    [[nodiscard]] int getNumDecks() const;
    [[nodiscard]] int getShoePenetrationValue() const;
    std::vector<Card>& getShoe();
    static int validateNumDecks(int numDecks);

    // Test seam. Don't use outside of testing
    explicit Shoe(std::vector<Card> cards);

};



