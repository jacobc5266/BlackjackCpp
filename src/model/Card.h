#pragma once
#include <string>
#include <optional>
#include <array>

/**
 * @brief Represents a standard playing card in a blackjack game.
 *
 * Encapsulates the card's rank, suit, and blackjack point values.
 */
class Card {
public:
    /**
     * @brief The four suits of a standard playing card deck.
     */
    enum class Suit {
        CLUBS,
        DIAMONDS,
        HEARTS,
        SPADES
    };

    /**
     * @brief The thirteen ranks of a standard playing card deck.
     */
    enum class Rank {
        TWO,
        THREE,
        FOUR,
        FIVE,
        SIX,
        SEVEN,
        EIGHT,
        NINE,
        TEN,
        JACK,
        QUEEN,
        KING,
        ACE
    };

private:
    Rank rank;
    Suit suit;
    int value{0};
    std::optional<int> altValue;

    /**
     * @brief Calculates the card's primary blackjack point value.
     *
     * Numbered cards retain their numeric value, face cards are
     * worth 10, and aces are worth 11.
     */
    [[nodiscard]] int initializeValue() const;

    /**
     * @brief Determines the card's alternate blackjack point value.
     * @return 1 for aces; std::nullopt otherwise.
     */
    [[nodiscard]] std::optional<int> initializeAltValue() const;

    /**
     * @brief Determines whether the card is a jack, queen, or king.
     */
    [[nodiscard]] bool isFaceCard() const;

public:
    /**
     * @brief Constructs a card and initializes its blackjack point values.
     * @param rank The card's rank.
     * @param suit The card's suit.
     */
    Card(Rank rank, Suit suit);

    /**
     * @brief Returns the card's rank.
     */
    [[nodiscard]] Rank getRank() const;

    /**
     * @brief Returns the card's suit.
     */
    [[nodiscard]] Suit getSuit() const;

    /**
     * @brief Returns the card's primary blackjack point value.
     */
    [[nodiscard]] int getValue() const;

    /**
     * @brief Returns the card's alternate blackjack point value.
     * @return 1 for aces; std::nullopt otherwise.
     */
    [[nodiscard]] std::optional<int> getAltValue() const;

    /**
     * @brief Returns the formatted rank and suit (e.g., "A♠", "10♦").
     */
    [[nodiscard]] std::string getDisplayValue() const;

    /**
     * @brief Compares two cards for equality by rank and suit.
     * @param other The card to compare against.
     * @return True if both rank and suit match.
     */
    bool operator==(const Card &other) const;

    /**
     * @brief Converts a suit to its corresponding display symbol.
     * @param suit The suit to convert.
     * @return The suit symbol (♣, ♦, ♥, or ♠).
     */
    static std::string getSuitSymbol(Suit suit);

    /**
     * @brief Converts a rank to its corresponding display symbol.
     * @param rank The rank to convert.
     * @return The numeric or abbreviated rank (2–10, J, Q, K, A).
     */
    static std::string getRankSymbol(Rank rank);

    /**
     * @brief Returns all four suits in a standard deck.
     */
    static constexpr std::array<Suit, 4> allSuits() {
        return {
            Suit::CLUBS,
            Suit::DIAMONDS,
            Suit::HEARTS,
            Suit::SPADES
        };
    }

    /**
     * @brief Returns all thirteen ranks in ascending order from two to ace.
     */
    static constexpr std::array<Rank, 13> allRanks() {
        return {
            Rank::TWO,
            Rank::THREE,
            Rank::FOUR,
            Rank::FIVE,
            Rank::SIX,
            Rank::SEVEN,
            Rank::EIGHT,
            Rank::NINE,
            Rank::TEN,
            Rank::JACK,
            Rank::QUEEN,
            Rank::KING,
            Rank::ACE
        };
    }
};
