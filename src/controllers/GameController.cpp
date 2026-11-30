//
// Created by Jacob Candelaria on 11/29/26.
//

#include "GameController.h"

#include "exceptions/CutCardReachedException.h"
#include "exceptions/EmptyShoeException.h"
#include "utils/GameIO.h"

Game GameController::configureGame() {
    // Prompt for game configurations
    const int numPlayers = GameIO::promptNumPlayers();
    const int numDecks = GameIO::promptNumDecks();
    const bool withLivePlayer = GameIO::promptInstantiateLivePlayer();

    // Prepare initial game build
    auto gameBuilder = Game::GameBuilder()
            .setNumDecks(numDecks)
            .setNumPlayers(numPlayers)
            .withLivePlayer(withLivePlayer);

    // Prompt live player seat configuration
    if (withLivePlayer) {
        gameBuilder.setLivePlayerSeat(GameIO::promptLivePlayerSeat(numPlayers));
    }

    // Build and return game
    return gameBuilder.build();
}

void GameController::playGame(Game &game) {
    try {
        do {
            game.playNextRound();
        } while (GameIO::promptContinueToNextRound());
    } catch (CutCardReachedException& e) {
        std::cerr << e.what() << '\n';
    } catch (EmptyShoeException& e) {
        std::cerr << e.what() << " Game over." << '\n';
    } catch (std::exception& e) {
        std::cerr << "An unexpected error occurred: " << e.what() << '\n';
    }
}

void GameController::run() {
    Game game = configureGame();
    playGame(game);
}
