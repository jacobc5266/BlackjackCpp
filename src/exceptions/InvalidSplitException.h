#pragma once

#include <stdexcept>
#include <string>

/**
 * @brief Exception thrown when attempting to split a hand that does not
 * contain exactly two cards of matching rank.
 */
class InvalidSplitException : public std::runtime_error {
public:
    /**
     * @brief Constructs an invalid split exception.
     * @param message Description of the error.
     */
    explicit InvalidSplitException(const std::string &message) : std::runtime_error(message) {
    }
};
