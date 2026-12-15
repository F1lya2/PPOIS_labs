#include "exceptions/InvalidCoordinate.h"

InvalidCoordinate::InvalidCoordinate(const std::string& message)
    : WeatherError(message) {}
