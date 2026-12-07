#pragma once
#include "Card.h"
#include <vector>
#include <random>

/**
 * @brief Represents a blackjack shoe containing one or more decks.
 *
 * Manages card population, shuffling, drawing, and cut card placement.
 */
class Shoe {
    int numDecks{1};
    std::vector<Card> shoe;
    int shoePenetrationValue{0};
    std::mt19937 gen;

    /**
     * @brief Populates the shoe with the configured number of standard decks.
     */
    [[nodiscard]] std::vector<Card> populateShoe() const;

    /**
     * @brief Randomly determines the cut card threshold based on shoe size.
     */
    void calculateShoePenetrationValue();

    /**
     * @brief Randomizes the order of cards in the shoe.
     */
    void shuffle();

public :
    /**
     * @brief Constructs a populated and shuffled shoe with a randomized cut card.
     * @param numDecks Number of decks (1-8).
     * @throws InvalidShoeInitializationException If the deck count is invalid.
     */
    explicit Shoe(int numDecks = 1);

    /**
     * @brief Removes and returns the last card in the shoe.
     * @throws EmptyShoeException If no cards remain.
     */
    Card drawCard();

    /**
     * @brief Indicates whether the remaining card count has reached or passed the cut card threshold.
     */
    [[nodiscard]] bool isCutCardReached() const;

    /**
     * @brief Indicates whether the shoe contains no remaining cards.
     */
    [[nodiscard]] bool isEmpty() const;

    /**
     * @brief Returns the configured number of decks.
     */
    [[nodiscard]] int getNumDecks() const;

    /**
     * @brief Returns the remaining card count threshold for the cut card.
     */
    [[nodiscard]] int getShoePenetrationValue() const;

    /**
     * @brief Returns a mutable reference to the remaining cards.
     */
    std::vector<Card> &getShoe();

    /**
     * @brief Validates the requested number of decks.
     * @param numDecks Number of decks to validate.
     * @return The validated deck count.
     * @throws InvalidShoeInitializationException If the deck count is outside 1-8.
     */
    static int validateNumDecks(int numDecks);

    /**
     * @brief Constructs a shoe with predetermined cards without shuffling.
     * @param cards Cards to populate the shoe.
     * @warning This is a test seam. DO NOT use outside of testing.
     */
    explicit Shoe(std::vector<Card> cards);
};
