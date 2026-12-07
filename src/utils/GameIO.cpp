#include "GameIO.h"
#include <sstream>
#include <thread>
#include <chrono>
#include <iostream>

void GameIO::displayGamePlayModes() {
    std::cout
            << "Select a gameplay mode:\n"
            << "[1] Automated gameplay (computer players only)\n"
            << "[2] Live gameplay (you and optional computer players)\n"
            << "Enter your choice: "
            << std::endl;
}

int GameIO::promptNumPlayers() {
    std::string input;
    int numPlayers{1};

    std::cout << "Enter the number of players (1-6): ";

    while (std::getline(std::cin, input)) {
        std::istringstream stream{input};

        if (stream >> numPlayers && numPlayers >= 1 && numPlayers <= 6) {
            return numPlayers;
        }

        std::cout << "Invalid input. Enter a number between 1 and 6: ";
    }

    throw std::runtime_error("Input stream closed");
}

int GameIO::promptNumDecks() {
    std::string input;
    int numDecks{1};

    std::cout << "Enter the number of decks in the shoe (1–6 decks): ";
    while (std::getline(std::cin, input)) {
        std::istringstream stream{input};

        if (stream >> numDecks && numDecks >= 1 && numDecks <= 6) {
            return numDecks;
        }

        std::cout << "Invalid input. Enter a number between 1 and 6: ";
    }

    throw std::runtime_error("Input stream closed");
}

bool GameIO::promptInstantiateLivePlayer() {
    std::string input;

    std::cout << "Would you like to participate in game play? [y/n]: ";

    while (std::getline(std::cin, input)) {
        if (!input.empty()) {
            const int choice = std::tolower(
                static_cast<unsigned char>(input.at(0))
            );

            if (choice == 'y' || choice == 'n') {
                return choice == 'y';
            }
        }

        std::cout << "Invalid input. Enter y or n: ";
    }

    throw std::runtime_error("Input stream closed");
}

int GameIO::promptLivePlayerSeat(const int numPlayers) {
    std::string input;
    int seat{};

    std::cout << "Select a seat (1-" << numPlayers
            << ") or press Enter for random assignment: ";

    while (std::getline(std::cin, input)) {
        if (input.empty()) {
            return -1;
        }

        std::istringstream stream{input};

        if (stream >> seat && seat >= 1 && seat <= numPlayers) {
            return seat;
        }

        std::cout << "Invalid input. Try again: ";
    }

    throw std::runtime_error("Input stream closed");
}

void GameIO::displayRoundResults(const Round &round) {
    displayRoundState(round, true, "", "", true);
}

void GameIO::clearTerminal() {
    std::cout << "\033[2J\033[H" << std::flush;
}

void GameIO::displayRoundState(
    const Round &round,
    const bool revealDealerHand,
    const std::string &activePlayerId,
    const std::string &activeHandId,
    const bool roundComplete
) {
    if (!gameplayOutputEnabled) {
        return;
    }

    clearTerminal();
    displayRoundHeader(round);

    const auto &dealerHand = round.getPlayers().back().getLastTurn().getHands().front();

    // Display each player's hands, move history, and current status.
    for (auto &player: round.getPlayers()) {
        auto &turn = player.getLastTurn();
        auto &hands = turn.getHands();

        const bool dealer = player.isDealer();
        const bool hideDealerHand = dealer && !revealDealerHand;
        const bool livePlayer = player.getStrategy().isLivePlayer();

        const std::string playerName = dealer ? "Dealer" : std::format("Player {}", player.getSeatNumber());

        const bool activePlayer = player.getPlayerId() == activePlayerId;
        bool activeHandReached = false;

        // Format and display each hand as a separate table row.
        for (int i = 0; i < hands.size(); i++) {
            const Hand &hand = hands.at(i);
            const bool active = activePlayer && hand.getHandId() == activeHandId;

            if (active) {
                activeHandReached = true;
            }

            const std::string cardDisplay = getCardDisplay(hand, hideDealerHand);
            const std::string moveDisplay = getMoveDisplay(turn, hand);

            const int handValue = hideDealerHand ? hand.getCards().front().getValue() : hand.getFinalHandValue();

            const std::string status = getHandStatus(
                hand,
                dealerHand,
                turn,
                hideDealerHand,
                roundComplete,
                livePlayer,
                active,
                activePlayer,
                activeHandReached
            );

            std::cout << std::format(
                "{:<12} {:<6} {:<24} {:<8} {:<15} {}\n",
                playerName,
                i + 1,
                cardDisplay,
                handValue,
                moveDisplay,
                status
            );
        }
    }

    std::cout << std::string(TABLE_WIDTH, '=') << '\n';
    std::cout << std::flush;
}

bool GameIO::promptContinueToNextRound() {
    std::string input;

    std::cout << "\nContinue to next round? [y/n]: ";

    while (std::getline(std::cin, input)) {
        if (!input.empty()) {
            const int choice = std::tolower(
                static_cast<unsigned char>(input.at(0))
            );

            if (choice == 'y' || choice == 'n') {
                return choice == 'y';
            }
        }

        std::cout << "Invalid input. Enter y or n: ";
    }

    throw std::runtime_error("Input stream closed");
}

void GameIO::displayMoveOptions(const bool canDouble, const bool canSplit) {
    constexpr std::string COLUMN_SPACE = "    ";
    std::cout << "\n[H] Hit" << COLUMN_SPACE << "[S] Stay";

    if (canDouble) {
        std::cout << COLUMN_SPACE << "[D] Double Down";
    }

    if (canSplit) {
        std::cout << COLUMN_SPACE << "[P] Split";
    }

    std::cout << "\n\nSelect your move: ";
}

char GameIO::promptPlayerMove(const bool canDouble, const bool canSplit) {
    std::string input;

    displayMoveOptions(canDouble, canSplit);

    while (std::getline(std::cin, input)) {
        if (!input.empty()) {
            const auto choice = static_cast<char>(
                std::tolower(static_cast<unsigned char>(input.at(0)))
            );

            if (choice == 'h' || // hit
                choice == 's' || // stay
                (canDouble && choice == 'd') || // double down
                (canSplit && choice == 'p')) {
                // split
                return choice;
            }
        }

        std::cout << "Invalid move. Select an available option.\n";
        displayMoveOptions(canDouble, canSplit);
    }

    throw std::runtime_error("Input stream closed");
}

void GameIO::pauseGameplay(const int secondsDelay) {
    if (!gameplayOutputEnabled) {
        return;
    }
    std::this_thread::sleep_for(
        std::chrono::milliseconds{secondsDelay * 1000}
    );
}

void GameIO::setGameplayOutputEnabled(const bool value) {
    gameplayOutputEnabled = value;
}

void GameIO::displayRoundHeader(const Round &round) {
    const std::string title = std::format(" ROUND {} ", round.getRoundNumber());

    std::cout << std::format("\n{:=^{}}\n", title, TABLE_WIDTH);

    std::cout << std::format(
        "{:<12} {:<6} {:<24} {:<8} {:<15} {}\n",
        "Player", "Hand", "Cards", "Value", "Moves", "Status"
    );

    std::cout << std::string(TABLE_WIDTH, '-') << '\n';
}

std::string GameIO::getMoveDisplay(const Turn &turn, const Hand &hand) {
    const auto &moveMap = turn.getMoveMap();
    std::string moveDisplay;

    if (moveMap.contains(hand.getHandId())) {
        for (const std::string &move: moveMap.at(hand.getHandId())) {
            if (!moveDisplay.empty()) {
                moveDisplay += " ";
            }

            moveDisplay += move;
        }
    }

    return moveDisplay;
}

std::string GameIO::getCardDisplay(const Hand &hand, const bool hideDealerHand) {
    const auto &cards = hand.getCards();
    std::string cardDisplay;

    for (int i = 0; i < cards.size(); i++) {
        if (!cardDisplay.empty()) {
            cardDisplay += " ";
        }

        if (hideDealerHand && i > 0) {
            cardDisplay += "[?]";
        } else {
            cardDisplay += cards.at(i).getDisplayValue();
        }
    }

    return cardDisplay;
}

std::string GameIO::getHandStatus(
    const Hand &hand,
    const Hand &dealerHand,
    const Turn &turn,
    const bool hideDealerHand,
    const bool roundComplete,
    const bool livePlayer,
    const bool active,
    const bool activePlayer,
    const bool activeHandReached
) {
    if (hideDealerHand) {
        return "Pending";
    }

    if (Hand::isBust(hand.getFinalHandValue())) {
        return "Bust";
    }

    if (roundComplete && !turn.isDealerTurn()) {
        if (Hand::isPush(dealerHand, hand)) {
            return "Push";
        }

        if (Hand::isPlayerWin(dealerHand, hand)) {
            return "Win";
        }

        return "Loss";
    }

    if (hand.isBlackjack()) {
        return "Blackjack";
    }

    if (roundComplete || turn.isTurnComplete()) {
        return "Complete";
    }

    if (active) {
        return livePlayer ? "Your turn" : "Playing";
    }

    if (activePlayer && !activeHandReached) {
        return "Complete";
    }

    return "Pending";
}
