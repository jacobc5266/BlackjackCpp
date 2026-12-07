#pragma once
#include <string>
#include <ostream>

/**
 * @brief Defines blackjack moves and their display representations.
 */
class Move {
public:
    /**
     * @brief Represents gameplay moves and pair-splitting decisions.
     */
    enum class EMove {
        DOUBLE_DOWN,
        HIT,
        SPLIT,
        STAY,
        DONT_SPLIT
    };

    /**
     * @brief Converts a move to its human-readable name.
     * @param move Move to convert.
     * @return Display name (e.g., "Double Down").
     * @throws std::invalid_argument If the move is unrecognized.
     */
    static std::string getReadableMove(EMove move);

    /**
     * @brief Converts a move to its abbreviated representation.
     * @param move Move to convert.
     * @return Move abbreviation (e.g., "DD", "H", "Sp").
     * @throws std::invalid_argument If the move is unrecognized.
     */
    static std::string getMoveAbbreviation(EMove move);

    /**
     * @brief Prints a human-readable move name for GoogleTest diagnostics.
     * @param move Move to print.
     * @param os Output stream.
     */
    friend void PrintTo(const EMove move, std::ostream *os) {
        *os << Move::getReadableMove(move);
    }
};
