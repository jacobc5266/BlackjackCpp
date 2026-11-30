//
// Created by Jacob Candelaria on 9/17/26.
//
#pragma once

#include <stdexcept>
#include <string>

class InvalidEnumOptionException : public std::invalid_argument {
public:
    explicit InvalidEnumOptionException(const std::string& message) : std::invalid_argument(message) {}

};
