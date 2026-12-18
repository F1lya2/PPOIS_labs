#include "exceptions/InvalidVerification.h"

InvalidVerification::InvalidVerification(const std::string& message)
    : WeatherError(message) {}
