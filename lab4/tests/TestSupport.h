#pragma once

#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

inline void check(bool passed, const char* expression, int line)
{
    if (!passed) {
        throw std::runtime_error("Line " + std::to_string(line) + ": " + expression);
    }
}

#define CHECK(...) check(static_cast<bool>((__VA_ARGS__)), #__VA_ARGS__, __LINE__)

template<class Exception, class Operation>
void expectException(Operation operation)
{
    try {
        operation();
    } catch (const Exception&) {
        return;
    }
    throw std::runtime_error("Expected exception was not thrown");
}

inline int runTestSuite(void (*suite)())
{
    try {
        suite();
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
