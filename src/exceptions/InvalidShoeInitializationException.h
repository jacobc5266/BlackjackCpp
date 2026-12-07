#pragma once

#include <stdexcept>

/**
 * @brief Exception thrown when initializing a shoe with an invalid deck count.
 */
class InvalidShoeInitializationException : public std::invalid_argument {
public :
    /**
     * @brief Constructs an invalid shoe initialization exception.
     * @param message Description of the error.
     */
    explicit InvalidShoeInitializationException(const std::string &message) : std::invalid_argument(message) {
    }
};
