//
// Created by Jacob Candelaria on 10/3/26.
//
#pragma once

#include <stdexcept>

class InvalidShoeInitializationException: public std::invalid_argument {
public :
    explicit InvalidShoeInitializationException(const std::string& message) : std::invalid_argument(message) {}
};
