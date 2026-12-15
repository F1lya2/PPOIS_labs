#include "exceptions/InvalidAlert.h"

InvalidAlert::InvalidAlert(const std::string& message)
    : WeatherError(message) {}
