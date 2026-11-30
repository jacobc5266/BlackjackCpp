//
// Created by Jacob Candelaria on 11/27/26.
//
#pragma once

#include <iostream>
#include <iomanip>
#include <format>

#include "model/Round.h"

class GameIO {
    inline static bool gameplayOutputEnabled{true};
    inline static constexpr int TABLE_WIDTH{80};

    static void clearTerminal();
    static void displayMoveOptions(bool canDouble, bool canSplit);
    static void displayRoundHeader(const Round& round);
    static std::string getMoveDisplay(const Turn& turn, const Hand& hand);
    static std::string getCardDisplay(const Hand& hand, bool hideDealerHand);

    static std::string getHandStatus(
        const Hand& hand,
        const Hand& dealerHand,
        const Turn& turn,
        bool hideDealerHand,
        bool roundComplete,
        bool livePlayer,
        bool active,
        bool activePlayer,
        bool activeHandReached
    );

public:
    // Game Config Options
    static void displayGamePlayModes();
    static int promptNumPlayers();
    static int promptNumDecks();
    static bool promptInstantiateLivePlayer();
    static int promptLivePlayerSeat(int numPlayers);

    // Round Options
    static void displayRoundResults(const Round& round);
    static void displayRoundState(
        const Round& round,
        bool revealDealerHand,
        const std::string& activePlayerId = "",
        const std::string& activeHandId = "",
        bool roundComplete = false
    );
    static bool promptContinueToNextRound();

    // Live Player IO
    static char promptPlayerMove(bool canDouble, bool canSplit);
    static void pauseGameplay(int secondsDelay);

    // Test Seam to Disable GameIO
    static void setGameplayOutputEnabled(bool value);

};


