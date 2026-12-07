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

/**
 * @brief Manages the configuration and state of a blackjack game.
 *
 * Maintains the shoe and players across successive rounds.
 */
class Game {
    inline static int nextId{0};
    std::string gameId;
    const int numDecks;
    const int numPlayers;
    const bool livePlayer;
    int livePlayerSeat;
    int numRounds{0};
    Shoe shoe;
    std::mt19937 gen;
    inline static const BasicStrategy basicStrategy{};
    inline static const DealerStrategy dealerStrategy{};
    inline static const LivePlayerStrategy livePlayerStrategy{};
    std::vector<Player> players;

    /**
     * @brief Generates a sequential game identifier prefixed with G.
     */
    static std::string generateNextId();

    /**
     * @brief Constructs a game and initializes its shoe and players.
     * @param numDecks Number of decks in the shoe.
     * @param numPlayers Number of players, excluding the dealer.
     * @param livePlayer Whether to include a live player.
     * @param livePlayerSeat Preferred seat of the live player.
     */
    Game(int numDecks, int numPlayers, bool livePlayer, int livePlayerSeat);

    /**
     * @brief Creates the players and dealer using their respective strategies.
     */
    void createPlayers();

    /**
     * @brief Randomly assigns the live player a seat between 1 and numPlayers.
     */
    void generateLivePlayerSeat();

    /**
     * @brief Creates an automated player using the basic strategy.
     * @param seatNumber Seat assigned to the player.
     */
    void generateNPC(int seatNumber);

    /**
     * @brief Creates the dealer at seat 0 using the dealer strategy.
     */
    void generateDealer();

public:
    /**
     * @brief Builder for configuring and constructing a Game instance.
     *
     * Provides default settings and validates configuration upon construction.
     */
    class GameBuilder {
        int numDecks{1};
        int numPlayers{1};
        bool livePlayer{false};
        int livePlayerSeat{-1};

    public:
        /**
         * @brief Sets the number of decks in the shoe.
         * @param value Number of decks.
         * @return Reference to this builder.
         */
        GameBuilder &setNumDecks(int value);

        /**
         * @brief Sets the number of players, excluding the dealer.
         * @param value Number of players (1-6).
         * @return Reference to this builder.
         */
        GameBuilder &setNumPlayers(int value);

        /**
         * @brief Configures live-player participation.
         * @param value Whether to include a live player.
         * @return Reference to this builder.
         */
        GameBuilder &withLivePlayer(bool value);

        /**
         * @brief Sets the preferred live-player seat.
         * @param value Seat number, or a value below 1 for random assignment.
         * @return Reference to this builder.
         */
        GameBuilder &setLivePlayerSeat(int value);

        /**
         * @brief Validates the configuration and constructs a Game instance.
         * @return The configured game.
         * @throws std::invalid_argument If the player count is outside 1-6
         * or the live-player seat exceeds the player count.
         */
        [[nodiscard]] Game build() const;
    };

    /**
     * @brief Creates and processes the next round using the existing shoe and players.
     */
    void playNextRound();

    /**
     * @brief Returns a GameBuilder with default configuration values.
     */
    static GameBuilder builder() {
        return GameBuilder{};
    }

    /**
     * @brief Returns the game's unique identifier.
     */
    const std::string &getGameId();

    /**
     * @brief Returns the number of decks configured for the shoe.
     */
    [[nodiscard]] const int &getNumDecks() const;

    /**
     * @brief Returns the number of players, excluding the dealer.
     */
    [[nodiscard]] const int &getNumPlayers() const;

    /**
     * @brief Indicates whether the game includes a live player.
     */
    [[nodiscard]] const bool &hasLivePlayer() const;

    /**
     * @brief Returns a mutable reference to the game's shoe.
     */
    Shoe &getShoe();

    /**
     * @brief Returns a mutable reference to the players, including the dealer.
     */
    std::vector<Player> &getPlayers();
};
