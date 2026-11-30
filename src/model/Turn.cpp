//
// Created by Jacob Candelaria on 9/29/26.
//

#include "Turn.h"

#include "exceptions/InvalidSplitException.h"
#include "strategy/Move.h"
#include "utils/GameIO.h"
#include <iostream>

#include "exceptions/InvalidEnumOptionException.h"

Turn::Turn(
    const std::string &playerId,
    const std::string &gameId,
    const std::string &roundId,
    Shoe &shoe,
    const Strategy &strategy,
    bool dealerTurn
) : turnId(generateNextId()),
    playerId(playerId),
    gameId(gameId),
    roundId(roundId),
    shoe(shoe),
    strategy(strategy),
    dealerTurn(dealerTurn) {
    initializeHand();
}

void Turn::dealCard() {
    if (!hands.empty()) {
        hands.front().addCard(shoe.drawCard());
    } else {
        initializeHand();
        hands.front().addCard(shoe.drawCard());
    }
}

void Turn::processMovesForHand(Hand &hand, const Card &dealerUpCard, std::vector<Hand> &newHands, const Round &round) {
    std::vector<std::string>& moves = moveMap[hand.getHandId()];
    Move::EMove move{Move::EMove::STAY};

    if (hand.isBlackjack()) {
        return;
    }

    do {
        GameIO::displayRoundState(
            round,
            dealerTurn,
            playerId,
            hand.getHandId()
        );
        GameIO::pauseGameplay(2);

        // Player is able to split up to 4 hands max
        const bool canSplit = hands.size() + newHands.size() < 4;
        move = strategy.determineMove(dealerUpCard, hand, canSplit);
        moves.push_back(Move::getMoveAbbreviation(move));

        switch (move) {
            case Move::EMove::STAY:
                break;
            case Move::EMove::SPLIT:
                try {
                    Hand newHand = hand.splitHand();
                    newHands.push_back(newHand);
                    hand.addCard(shoe.drawCard());
                } catch (InvalidSplitException &e) {
                    std::cout << "Attempt to split hand failed: " << e.what() << std::endl;
                }
                break;
            case Move::EMove::HIT:
                hand.addCard(shoe.drawCard());
                break;
            case Move::EMove::DOUBLE_DOWN:
                hand.addCard(shoe.drawCard());
                break;
            default:
                throw InvalidEnumOptionException("Invalid move returned: " + Move::getReadableMove(move));
        }
    } while (move != Move::EMove::STAY && move != Move::EMove::DOUBLE_DOWN && !Hand::isBust(hand.getFinalHandValue()));
}

void Turn::processMovesForTurn(const Card &dealerUpCard, const Round &round) {
    std::vector<Hand> newHands;

    for (int i = 0; i < hands.size(); i++) {
        if (hands.at(i).getCards().size() == 1) {
            hands.at(i).addCard(shoe.drawCard());
        }

        processMovesForHand(hands.at(i), dealerUpCard, newHands, round);
        hands.at(i).calculateHandValue();

        for (Hand &hand: newHands) {
            hands.push_back(std::move(hand));
        }

        newHands.clear();
    }

    turnComplete = true;
}

std::string Turn::getRoundId() const {
    return roundId;
}

std::string Turn::getPlayerId() const {
    return playerId;
}

std::string Turn::getGameId() const {
    return gameId;
}

std::string Turn::getTurnId() const {
    return turnId;
}

bool Turn::isTurnComplete() const {
    return turnComplete;
}

bool Turn::isDealerTurn() const {
    return dealerTurn;
}

std::vector<Hand> &Turn::getHands() {
    return hands;
}

const std::map<std::string, std::vector<std::string>>& Turn::getMoveMap() const {
    return moveMap;
}

void Turn::initializeHand() {
    hands.emplace_back(gameId, playerId, turnId, roundId);
}

std::string Turn::generateNextId() {
    return "T" + std::to_string(++nextId);
}
