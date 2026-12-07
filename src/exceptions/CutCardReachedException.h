#pragma once

#include <stdexcept>
#include <string>

/**
 * @brief Exception thrown when a new round cannot begin because
 * the shoe has reached the cut card.
 */
class CutCardReachedException : public std::runtime_error {
public:
    /**
     * @brief Constructs a cut card exception.
     * @param message Description of the error.
     */
    explicit CutCardReachedException(const std::string &message) : std::runtime_error(message) {
    }
};
