#include "exceptions/InvalidObservation.h"

InvalidObservation::InvalidObservation(const std::string& message)
    : WeatherError(message) {}
