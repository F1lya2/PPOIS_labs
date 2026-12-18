#pragma once

#include <cmath>
#include <stdexcept>
#include <string>

inline void check(bool passed, const char* expression, const char* file, int line) {
    if (!passed) throw std::runtime_error(std::string(file) + ":" + std::to_string(line) + ": " + expression);
}

template <typename Exception, typename Action>
Exception expectThrows(Action action, const char* expression, const char* file, int line) {
    try {
        action();
    } catch (const Exception& expected) {
        return expected;
    }
    throw std::runtime_error(std::string(file) + ":" + std::to_string(line) + ": expected exception from " + expression);
}

#define CHECK(expression) check(static_cast<bool>(expression), #expression, __FILE__, __LINE__)
#define NEAR(actual, expected) CHECK(std::abs((actual) - (expected)) < 0.000001)
#define THROWS(type, ...) expectThrows<type>([&] { static_cast<void>(__VA_ARGS__); }, #__VA_ARGS__, __FILE__, __LINE__)
