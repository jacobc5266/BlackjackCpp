//
// Created by Jacob Candelaria on 9/17/26.
//
#pragma once
#include <string>
#include <vector>
#include <random>
#include <stdexcept>

#include "Shoe.h"
#include "Player.h"
#include "strategy/BasicStrategy.h"
#include "strategy/DealerStrategy.h"
#include "strategy/LivePlayerStrategy.h"


class Game {
    inline static int nextId {0};
    std::string gameId;
    const int numDecks;
    const int numPlayers;
    const bool livePlayer;
    int livePlayerSeat;
    int numRounds {0};
    Shoe shoe;
    std::mt19937 gen;
    inline static const BasicStrategy basicStrategy{};
    inline static const DealerStrategy dealerStrategy{};
    inline static const LivePlayerStrategy livePlayerStrategy{};
    std::vector<Player> players;

    static std::string generateNextId();
    Game(int numDecks, int numPlayers, bool livePlayer, int livePlayerSeat);

    void createPlayers();
    void generateLivePlayerSeat();
    void generateNPC(int seatNumber);
    void generateDealer();

public:

    class GameBuilder {
        int numDecks {1};
        int numPlayers {1};
        bool livePlayer {false};
        int livePlayerSeat {-1};

    public:

        GameBuilder& setNumDecks(int value);
        GameBuilder& setNumPlayers(int value);
        GameBuilder& withLivePlayer(bool value);
        GameBuilder& setLivePlayerSeat(int value);

        [[nodiscard]] Game build() const;
    };

    void playNextRound();

    static GameBuilder builder() {
        return GameBuilder{};
    }

    const std::string& getGameId();
    [[nodiscard]] const int& getNumDecks() const;
    [[nodiscard]] const int& getNumPlayers() const;
    [[nodiscard]] const bool& hasLivePlayer() const;
    Shoe& getShoe();
    std::vector<Player>& getPlayers();
};

