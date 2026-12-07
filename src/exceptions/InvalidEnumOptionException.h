#pragma once

#include <stdexcept>
#include <string>

/**
 * @brief Exception thrown when an unrecognized or unsupported enum value is encountered.
 */
class InvalidEnumOptionException : public std::invalid_argument {
public:
    /**
     * @brief Constructs an invalid enum option exception.
     * @param message Description of the error.
     */
    explicit InvalidEnumOptionException(const std::string &message) : std::invalid_argument(message) {
    }
};
