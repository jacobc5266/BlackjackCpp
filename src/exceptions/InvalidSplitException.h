//
// Created by Jacob Candelaria on 9/29/26.
//
#pragma once

#include <stdexcept>
#include <string>

class InvalidSplitException : public std::runtime_error {
public:
    explicit InvalidSplitException(const std::string& message) : std::runtime_error(message) {}
};
