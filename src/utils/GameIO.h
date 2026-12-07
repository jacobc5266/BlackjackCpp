#pragma once

#include <iomanip>

#include "model/Round.h"

/**
 * @brief Handles terminal input and output for blackjack gameplay.
 *
 * Provides configuration prompts, move selection, and round displays.
 */
class GameIO {
    inline static bool gameplayOutputEnabled{true};
    static constexpr int TABLE_WIDTH{80};

    /**
     * @brief Clears the terminal and resets the cursor position.
     */
    static void clearTerminal();

    /**
     * @brief Displays the available moves for the current hand.
     * @param canDouble Whether doubling down is permitted.
     * @param canSplit Whether splitting is permitted.
     */
    static void displayMoveOptions(bool canDouble, bool canSplit);

    /**
     * @brief Displays the round number and gameplay table headings.
     * @param round Current round.
     */
    static void displayRoundHeader(const Round &round);

    /**
     * @brief Formats a hand's move history as space-separated abbreviations.
     * @param turn Turn containing the move history.
     * @param hand Hand whose moves are displayed.
     */
    static std::string getMoveDisplay(const Turn &turn, const Hand &hand);

    /**
     * @brief Formats a hand's cards for display.
     * @param hand Hand to display.
     * @param hideDealerHand Whether to conceal all cards except the first.
     */
    static std::string getCardDisplay(const Hand &hand, bool hideDealerHand);

    /**
     * @brief Determines a hand's display status based on gameplay progression.
     * @param hand Hand being evaluated.
     * @param dealerHand Dealer's hand used to determine outcomes.
     * @param turn Turn associated with the hand.
     * @param hideDealerHand Whether the dealer's hand is concealed.
     * @param roundComplete Whether the round has completed.
     * @param livePlayer Whether the participant is a human player.
     * @param active Whether this is the currently active hand.
     * @param activePlayer Whether this hand belongs to the active player.
     * @param activeHandReached Whether the active player's current hand has been reached.
     * @return Gameplay status or final outcome.
     */
    static std::string getHandStatus(
        const Hand &hand,
        const Hand &dealerHand,
        const Turn &turn,
        bool hideDealerHand,
        bool roundComplete,
        bool livePlayer,
        bool active,
        bool activePlayer,
        bool activeHandReached
    );

public:
    // Game Config Options

    /**
     * @brief Displays the automated and live gameplay mode options.
     */
    static void displayGamePlayModes();

    /**
     * @brief Prompts for and validates the number of players.
     * @return Number of players (1-6).
     * @throws std::runtime_error If the input stream closes.
     */
    static int promptNumPlayers();

    /**
     * @brief Prompts for and validates the number of decks.
     * @return Number of decks (1-6).
     * @throws std::runtime_error If the input stream closes.
     */
    static int promptNumDecks();

    /**
     * @brief Prompts whether to include a live player.
     * @return True if live-player participation is selected.
     * @throws std::runtime_error If the input stream closes.
     */
    static bool promptInstantiateLivePlayer();

    /**
     * @brief Prompts the live player to select a seat.
     * @param numPlayers Number of available player seats.
     * @return Selected seat, or -1 for random assignment.
     * @throws std::runtime_error If the input stream closes.
     */
    static int promptLivePlayerSeat(int numPlayers);

    // Round Options

    /**
     * @brief Displays final hand outcomes with the dealer's cards revealed.
     * @param round Completed round.
     */
    static void displayRoundResults(const Round &round);

    /**
     * @brief Displays the current round's cards, values, moves, and hand statuses.
     * @param round Current round.
     * @param revealDealerHand Whether to reveal all dealer cards.
     * @param activePlayerId Identifier of the active player, if any.
     * @param activeHandId Identifier of the active hand, if any.
     * @param roundComplete Whether to display final outcomes.
     */
    static void displayRoundState(
        const Round &round,
        bool revealDealerHand,
        const std::string &activePlayerId = "",
        const std::string &activeHandId = "",
        bool roundComplete = false
    );

    /**
     * @brief Prompts whether to continue to the next round.
     * @return True if the player chooses to continue.
     * @throws std::runtime_error If the input stream closes.
     */
    static bool promptContinueToNextRound();

    // Live Player IO

    /**
     * @brief Prompts the live player for a valid gameplay move.
     * @param canDouble Whether doubling down is permitted.
     * @param canSplit Whether splitting is permitted.
     * @return Selected move character ('h', 's', 'd', or 'p').
     * @throws std::runtime_error If the input stream closes.
     */
    static char promptPlayerMove(bool canDouble, bool canSplit);

    /**
     * @brief Pauses gameplay when gameplay output is enabled.
     * @param secondsDelay Duration of the pause in seconds.
     */
    static void pauseGameplay(int secondsDelay);

    // Test Seam to Disable GameIO

    /**
     * @brief Enables or disables round displays and gameplay delays.
     * @param value Whether gameplay output is enabled.
     * @note Intended for suppressing output and delays during testing.
     */
    static void setGameplayOutputEnabled(bool value);
};
