#include "exceptions/MissingObservation.h"

MissingObservation::MissingObservation(const std::string& message)
    : WeatherError(message) {}
