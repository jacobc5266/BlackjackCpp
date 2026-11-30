//
// Created by Jacob Candelaria on 9/25/26.
//
#pragma once
#include <string>
#include <ostream>


class Move {
public:
    enum class EMove {
        DOUBLE_DOWN,
        HIT,
        SPLIT,
        STAY,
        DONT_SPLIT
    };

    static std::string getReadableMove(EMove move);
    static std::string getMoveAbbreviation(EMove move);

    friend void PrintTo(EMove move, std::ostream* os) {
        *os << Move::getReadableMove(move);
    }
};

