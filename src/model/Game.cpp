#include "Game.h"

#include "Round.h"

Game::Game(const int numDecks, const int numPlayers, const bool livePlayer,
           const int livePlayerSeat) : gameId(generateNextId()),
                                       numDecks(numDecks),
                                       numPlayers(numPlayers),
                                       livePlayer(livePlayer),
                                       livePlayerSeat(livePlayerSeat),
                                       shoe(numDecks),
                                       gen(std::random_device{}()) {
    createPlayers();
}

void Game::createPlayers() {
    if (livePlayer &&livePlayerSeat<1) {
        generateLivePlayerSeat();
    }

    for (int seat = 1; seat <= numPlayers; seat++) {
        if (livePlayer &&seat == livePlayerSeat)
        {
            const bool lastSeat = seat == numPlayers;
            players.emplace_back(gameId, seat, livePlayerStrategy, lastSeat);
        } else {
            generateNPC(seat);
        }
    }

    generateDealer();
}

void Game::playNextRound() {
    Round round{gameId, ++numRounds, shoe, players};
    round.processTurns();
}

void Game::generateLivePlayerSeat() {
    std::uniform_int_distribution<> dis(1, numPlayers);
    livePlayerSeat = dis(gen);
}

void Game::generateNPC(int seatNumber) {
    const bool lastSeat = seatNumber == numPlayers;
    players.emplace_back(gameId, seatNumber, basicStrategy, lastSeat);
}

void Game::generateDealer() {
    players.emplace_back(gameId, 0, dealerStrategy, false, true);
}

Game::GameBuilder &Game::GameBuilder::setNumDecks(const int value) {
    numDecks = value;
    return *this;
}

Game::GameBuilder &Game::GameBuilder::setNumPlayers(const int value) {
    numPlayers = value;
    return *this;
}

Game::GameBuilder &Game::GameBuilder::withLivePlayer(const bool value) {
    livePlayer = value;
    return *this;
}

Game::GameBuilder &Game::GameBuilder::setLivePlayerSeat(const int value) {
    livePlayerSeat = value;
    return *this;
}

Game Game::GameBuilder::build() const {
    if (numPlayers < 1 || numPlayers > 6) {
        throw std::invalid_argument("There can be 1 – 6 players. Enter a value between 1 and 6");
    }

    if (livePlayerSeat > numPlayers) {
        throw std::invalid_argument(std::format("Your seat number must be between 1 and {}. "
                                                "Entering a value less than 1 assigns a random seat number.", numPlayers));
    }

    return Game{
        numDecks,
        numPlayers,
        livePlayer,
        livePlayerSeat
    };
}

const std::string &Game::getGameId() {
    return gameId;
}

const int &Game::getNumDecks() const {
    return numDecks;
}

const int &Game::getNumPlayers() const {
    return numPlayers;
}

const bool &Game::hasLivePlayer() const {
    return livePlayer;
}

Shoe &Game::getShoe() {
    return shoe;
}

std::vector<Player> &Game::getPlayers() {
    return players;
}

std::string Game::generateNextId() {
    return "G" + std::to_string(++nextId);
}
