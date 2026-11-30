//
// Created by Jacob Candelaria on 9/25/26.
//

#include "Move.h"

std::string Move::getReadableMove(const EMove move) {
    switch (move) {
        case EMove::DOUBLE_DOWN:
            return "Double Down";
        case EMove::HIT:
            return "Hit";
        case EMove::SPLIT:
            return "Split";
        case EMove::STAY:
            return "Stay";
        case EMove::DONT_SPLIT:
            return "Don't Split";
        default:
            throw std::invalid_argument("Unknown move");
    }
}

std::string Move::getMoveAbbreviation(const EMove move) {
    switch (move) {
        case EMove::DOUBLE_DOWN:
            return "DD";
        case EMove::HIT:
            return "H";
        case EMove::SPLIT:
            return "Sp";
        case EMove::STAY:
            return "St";
        case EMove::DONT_SPLIT:
            return "DSp";
        default:
            throw std::invalid_argument("Unknown move");
    }
}