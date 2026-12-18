#pragma once

#include "exceptions/InvalidVerification.h"
#include <cmath>
#include <cstddef>

constexpr int maxSimulationHour = 24 * 365;
constexpr double pi = 3.14159265358979323846;

inline bool inRange(double value, double low, double high) {
    return std::isfinite(value) && value >= low && value <= high;
}

inline double radians(double degrees) {
    return degrees * pi / 180.0;
}

inline double average(double total, std::size_t count) {
    if (count == 0) throw InvalidVerification("No verification pairs.");
    return total / static_cast<double>(count);
}
