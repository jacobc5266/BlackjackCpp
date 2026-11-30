//
// Created by Jacob Candelaria on 9/17/26.
//
#pragma once
#include <string>
#include <optional>
#include <array>


class Card {
public:
    enum class Suit {
        CLUBS,
        DIAMONDS,
        HEARTS,
        SPADES
    };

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

    [[nodiscard]] int initializeValue() const;

    [[nodiscard]] std::optional<int> initializeAltValue() const;

    [[nodiscard]] bool isFaceCard() const;

public:
    Card(Rank rank, Suit suit);

    [[nodiscard]] Rank getRank() const;

    [[nodiscard]] Suit getSuit() const;

    [[nodiscard]] int getValue() const;

    [[nodiscard]] std::optional<int> getAltValue() const;

    [[nodiscard]] std::string getDisplayValue() const;

    bool operator==(const Card &other) const;

    static std::string getSuitSymbol(Suit suit);

    static std::string getRankSymbol(Rank rank);

    static constexpr std::array<Suit, 4> allSuits() {
        return {
            Suit::CLUBS,
            Suit::DIAMONDS,
            Suit::HEARTS,
            Suit::SPADES
        };
    }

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
