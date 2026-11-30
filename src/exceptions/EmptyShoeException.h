//
// Created by Jacob Candelaria on 11/29/26.
//
#pragma once
#include <stdexcept>
#include <string>

class EmptyShoeException : public std::runtime_error {
public:
    explicit EmptyShoeException(const std::string& message) : std::runtime_error(message) {}
};
