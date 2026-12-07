#pragma once
#include <stdexcept>
#include <string>

/**
 * @brief Exception thrown when attempting to draw a card from an empty shoe.
 */
class EmptyShoeException : public std::runtime_error {
public:
    /**
     * @brief Constructs an empty shoe exception.
     * @param message Description of the error.
     */
    explicit EmptyShoeException(const std::string &message) : std::runtime_error(message) {
    }
};
