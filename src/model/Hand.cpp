//
// Created by Jacob Candelaria on 9/25/26.
//

#include "Hand.h"

#include "exceptions/InvalidSplitException.h"

Hand::Hand(
    const std::string &gameId,
    const std::string &playerId,
    const std::string &turnId,
    const std::string &roundId
) : gameId(gameId),
    playerId(playerId),
    turnId(turnId),
    roundId(roundId),
    handId(generateNextId()) {
}

Hand::Hand(
    const std::string &gameId,
    const std::string &playerId,
    const std::string &turnId,
    const std::string &roundId,
    const Card &card
) : gameId(gameId),
    playerId(playerId),
    turnId(turnId),
    roundId(roundId),
    handId(generateNextId()),
    fromSplit(true) {
    cards.push_back(card);
    calculateHandValue();
}

void Hand::calculateHandValue() {
    handValue = 0;
    altHandValue = 0;
    int acesCountedAsEleven{0};

    for (const Card &card: cards) {
        handValue += card.getValue();
        // altHandValue uses value for the highest hand value until the value busts and there are Aces in hand
        altHandValue += card.getValue();

        if (card.getRank() == Card::Rank::ACE) {
            ++acesCountedAsEleven;
        }

        /*
         * altHandValue represents the highest possible hand total after converting
         * Aces from 11 to 1 to avoid the hand exceeding 21
        */
        while (altHandValue > 21 && acesCountedAsEleven > 0) {
            altHandValue -= 10;
            acesCountedAsEleven--;
        }
    }

    // a soft hand is a hand that includes an Ace being counted as 11 and the hand value does not exceed 21
    softHand = acesCountedAsEleven > 0 && altHandValue <= 21;

    updateFinalHandValue();
}

void Hand::addCard(const Card &card) {
    cards.push_back(card);
    calculateHandValue();
}

Hand Hand::splitHand() {
    if (cards.empty()) {
        throw InvalidSplitException("Cannot Split an Empty Hand.");
    }
    if (cards.size() != 2) {
        throw InvalidSplitException("Hand must contain exactly 2 cards to be split.");
    }
    if (cards.at(0).getRank() != cards.at(1).getRank()) {
        throw InvalidSplitException("Hand must have the same rank to split.");
    }

    const Card removedCard = cards.at(1);
    cards.erase(cards.begin() + 1);
    calculateHandValue();
    fromSplit = true;

    return Hand{gameId, playerId, turnId, roundId, removedCard};
}

std::string Hand::getGameId() const {
    return gameId;
}

std::string Hand::getPlayerId() const {
    return playerId;
}

std::string Hand::getRoundId() const {
    return roundId;
}

std::string Hand::getHandId() const {
    return handId;
}

bool Hand::isSoft() const {
    return softHand;
}

bool Hand::isBlackjack() const {
    if (cards.size() != 2) {
        return false; // Ensures blackjack is only considered for two cards in a hand
    }

    if (fromSplit) {
        return false; // Two cards totalling 21 after a split are not considered a blackjack
    }

    const Card firstCard = cards.front();
    const Card secondCard = cards.back();

    return (firstCard.getRank() == Card::Rank::ACE && secondCard.getValue() == 10) ||
           (firstCard.getValue() == 10 && secondCard.getRank() == Card::Rank::ACE);
}

bool Hand::isFromSplit() const {
    return fromSplit;
}

int Hand::getHandValue() const {
    return handValue;
}

int Hand::getAltHandValue() const {
    return altHandValue;
}

std::vector<Card> Hand::getCards() const {
    return cards;
}

void Hand::updateFinalHandValue() {
    if (isBust(handValue) || isBust(altHandValue)) {
        finalHandValue = std::min(handValue, altHandValue);
    } else if (!isBust(handValue) && !isBust(altHandValue)) {
        finalHandValue = std::max(handValue, altHandValue);
    }
}

int Hand::getFinalHandValue() const {
    return finalHandValue;
}

bool Hand::isBust(const int handValue) {
    return handValue > 21;
}

bool Hand::isPush(const Hand& dealerHand, const Hand& playerHand) {
    const int dealerValue = dealerHand.getFinalHandValue();
    const int playerValue = playerHand.getFinalHandValue();

    // A busted hand cannot result in a push
    if (isBust(dealerValue) || isBust(playerValue)) {
        return false;
    }

    // Both must have blackjack to push
    if (dealerHand.isBlackjack() || playerHand.isBlackjack()) {
        return dealerHand.isBlackjack() && playerHand.isBlackjack();
    }

    // All other matching hand values result in a push
    return dealerValue == playerValue;
}

bool Hand::isPlayerWin(const Hand &dealerHand, const Hand &playerHand) {
    const bool dealerBust = isBust(dealerHand.getFinalHandValue());
    const bool playerBust = isBust(playerHand.getFinalHandValue());
    if (dealerBust && !playerBust) {
        return true;
    }
    if (!dealerBust && !playerBust) {
        if (!dealerHand.isBlackjack() && playerHand.isBlackjack()) {
            return true;
        }
        if (playerHand.getFinalHandValue() > dealerHand.getFinalHandValue()) {
            return true;
        }

    }
    return false;
}

std::string Hand::generateNextId() {
    return "H" + std::to_string(++nextId);
}
