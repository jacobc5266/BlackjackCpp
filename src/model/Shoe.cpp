//
// Created by Jacob Candelaria on 9/17/26.
//

#include "Shoe.h"
#include <cmath>
#include <algorithm>
#include <utility>

#include "exceptions/EmptyShoeException.h"
#include "exceptions/InvalidShoeInitializationException.h"
#include "utils/DeckFactory.h"

Shoe::Shoe(const int numDecks) : numDecks(validateNumDecks(numDecks)),
                                 shoe(populateShoe()),
                                 gen(std::random_device{}()) {
    shuffle();
    calculateShoePenetrationValue();
}

std::vector<Card> Shoe::populateShoe() const {
    std::vector<Card> tempShoe;
    tempShoe.reserve(numDecks * 52);
    for (int i = 0; i < numDecks; i++) {
        std::vector<Card> deck = DeckFactory::createDeck();
        tempShoe.insert(tempShoe.end(), deck.begin(), deck.end());
    }
    return tempShoe;
}

void Shoe::calculateShoePenetrationValue() {
    const int totalCards = static_cast<int>(shoe.size());

    // Calculate the min/max cut position based on number of cards in the shoe
    // 25% for single deck
    const int minCutPosition = (totalCards > 52) ? 30 : totalCards / 4;

    // 50% for single deck
    const int maxCutPosition = (totalCards > 52) ? static_cast<int>(std::round(totalCards * 0.3)) : totalCards / 2;

    // Calculate the random position for the cut within the specified range
    std::uniform_int_distribution<> dis(minCutPosition, maxCutPosition);
    shoePenetrationValue = dis(gen);
}

void Shoe::shuffle() {
    std::ranges::shuffle(shoe, gen);
}

Card Shoe::drawCard() {
    if (shoe.empty()) {
        throw EmptyShoeException("Shoe is empty. Cannot draw more cards.");
    }

    const Card card = shoe.back();
    shoe.pop_back();
    return card;
}

bool Shoe::isCutCardReached() const {
    return static_cast<int>(shoe.size()) <= shoePenetrationValue;
}

bool Shoe::isEmpty() const {
    return shoe.empty();
}

int Shoe::getNumDecks() const {
    return numDecks;
}

int Shoe::getShoePenetrationValue() const {
    return shoePenetrationValue;
}

std::vector<Card>& Shoe::getShoe() {
    return shoe;
}

int Shoe::validateNumDecks(const int numDecks) {
    if (numDecks <= 0 || numDecks > 8) {
        throw InvalidShoeInitializationException("Invalid number of decks provided. "
            "Please enter a number between 1 and 8.");
    }
    return numDecks;
}

// Test seam. Don't use outside of testing
Shoe::Shoe(std::vector<Card> cards) :
shoe(std::move(cards)),
gen(std::random_device{}()) {
    calculateShoePenetrationValue();
}
