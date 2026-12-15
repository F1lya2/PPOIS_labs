#include "exceptions/InvalidTime.h"

InvalidTime::InvalidTime(const std::string& message)
    : WeatherError(message) {}
