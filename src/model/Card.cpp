//
// Created by Jacob Candelaria on 9/17/26.
//

#include "Card.h"

#include <iostream>
#include <stdexcept>

#include "exceptions/InvalidEnumOptionException.h"

Card::Card(const Rank rank, const Suit suit) : rank(rank),
                                               suit(suit),
                                               value(initializeValue()),
                                               altValue(initializeAltValue()) {
}

int Card::initializeValue() const {
    if (isFaceCard()) {
        return 10;
    } else if (rank == Rank::ACE) {
        return 11;
    } else {
        return std::stoi(getRankSymbol(rank));
    }
}

std::optional<int> Card::initializeAltValue() const {
    if (rank == Rank::ACE) {
        return std::optional<int>{1};
    }

    return std::nullopt;
}

bool Card::isFaceCard() const {
    return rank == Rank::JACK ||
           rank == Rank::QUEEN ||
           rank == Rank::KING;
}

Card::Rank Card::getRank() const {
    return rank;
}

Card::Suit Card::getSuit() const {
    return suit;
}

int Card::getValue() const {
    return value;
}

std::optional<int> Card::getAltValue() const {
    return altValue;
}

std::string Card::getDisplayValue() const {
    return getRankSymbol(getRank()) + getSuitSymbol(getSuit());
}

std::string Card::getSuitSymbol(const Suit suit) {
    switch (suit) {
        case Suit::CLUBS:
            return "♣";
        case Suit::DIAMONDS:
            return "♦";
        case Suit::HEARTS:
            return "♥";
        case Suit::SPADES:
            return "♠";
        default:
            throw InvalidEnumOptionException("Unknown suit");
    }
}

std::string Card::getRankSymbol(const Rank rank) {
    switch (rank) {
        case Rank::TWO:
            return "2";
        case Rank::THREE:
            return "3";
        case Rank::FOUR:
            return "4";
        case Rank::FIVE:
            return "5";
        case Rank::SIX:
            return "6";
        case Rank::SEVEN:
            return "7";
        case Rank::EIGHT:
            return "8";
        case Rank::NINE:
            return "9";
        case Rank::TEN:
            return "10";
        case Rank::JACK:
            return "J";
        case Rank::QUEEN:
            return "Q";
        case Rank::KING:
            return "K";
        case Rank::ACE:
            return "A";
        default:
            throw std::invalid_argument("Unknown rank");
    }
}

bool Card::operator==(const Card &other) const {
    return rank == other.rank
           && suit == other.suit;
}
