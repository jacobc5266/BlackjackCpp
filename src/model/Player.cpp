//
// Created by Jacob Candelaria on 9/17/26.
//

#include "Player.h"

Player::Player(
    const std::string& gameId,
    const int seatNumber,
    const Strategy& strategy,
    const bool lastSeat,
    const bool dealer
) : playerId(generateNextId()),
    gameId(gameId),
    seatNumber(seatNumber),
    lastSeat(lastSeat),
    dealer(dealer),
    strategy(strategy) {
}

void Player::createNewTurn(const std::string &roundId, Shoe &shoe) {
    Turn turn{playerId, gameId, roundId, shoe, strategy, dealer};
    turns.push_back(turn);
}

Turn& Player::getLastTurn() {
    return turns.back();
}

std::string Player::getPlayerId() const {
    return playerId;
}

std::string Player::getGameId() const {
    return gameId;
}

int Player::getSeatNumber() const {
    return seatNumber;
}

bool Player::isLastSeat() const {
    return lastSeat;
}

void Player::setLastSeat(const bool lastSeat_) {
    this->lastSeat = lastSeat_;
}

bool Player::isDealer() const {
    return dealer;
}

const Strategy& Player::getStrategy() const {
    return strategy;
}

std::vector<Turn> Player::getTurns() {
    return turns;
}

std::string Player::generateNextId() {
    return "P" + std::to_string(++nextId);
}
