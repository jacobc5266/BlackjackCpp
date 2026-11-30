//
// Created by Jacob Candelaria on 10/11/26.
//

#include "Round.h"
#include "exceptions/CutCardReachedException.h"
#include "utils/GameIO.h"


Round::Round(
    const std::string& gameId,
    const int roundNumber,
    Shoe& shoe,
    std::vector<Player> &players) :
gameId(gameId),
roundId(generateNextId()),
roundNumber(roundNumber),
shoe(shoe),
players(players) {
    initializeRound();
}

void Round::dealCards() const {
    for (auto &player : players) {
        player.getLastTurn().dealCard();
    }
    for (auto &player : players) {
        player.getLastTurn().dealCard();
    }
}

void Round::initializeTurns() const {
    for (auto& player : players) {
        player.createNewTurn(roundId, shoe);
    }
}

void Round::initializeRound() {
    if (shoe.isCutCardReached()) {
        throw CutCardReachedException("Cut Card Has Been Reached. Cannot start new round. Game Over.");
    }
    initializeTurns();
    dealCards();
    dealerUpCard = players.back().getLastTurn().getHands().front().getCards().front();
}

void Round::processTurns() {
    GameIO::displayRoundState(*this, false);

    if (isDealerBlackjack()) {
        allTurnsComplete = true;
        GameIO::displayRoundResults(*this);
        return;
    }

    for (auto& player : players) {
        player.getLastTurn().processMovesForTurn(dealerUpCard.value(), *this);
    }

    allTurnsComplete = true;
    GameIO::displayRoundResults(*this);
}

bool Round::isDealerBlackjack() const {
    Turn& dealerTurn = players.back().getLastTurn();
    return dealerTurn.getHands().front().isBlackjack();
}

bool Round::isDealerBust() const {
    Turn& dealerTurn = players.back().getLastTurn();
    const Hand dealerHand = dealerTurn.getHands().front();
    return Hand::isBust(dealerHand.getFinalHandValue());
}

bool Round::isAllTurnsComplete() const {
    return allTurnsComplete;
}

std::string Round::getRoundId() const {
    return roundId;
}

std::string Round::getGameId() const {
    return gameId;
}

int Round::getRoundNumber() const {
    return roundNumber;
}

Shoe& Round::getShoe() {
    return shoe;
}

std::vector<Player>& Round::getPlayers() const {
    return players;
}

const Card& Round::getDealerUpCard() const {
    return dealerUpCard.value();
}

std::string Round::generateNextId() {
    return "R" + std::to_string(++nextId);
}
