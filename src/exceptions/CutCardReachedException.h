//
// Created by Jacob Candelaria on 11/6/26.
//
#pragma once

#include <stdexcept>
#include <string>

class CutCardReachedException : public std::runtime_error {
public:
    explicit CutCardReachedException(const std::string& message) : std::runtime_error(message) {}
};
