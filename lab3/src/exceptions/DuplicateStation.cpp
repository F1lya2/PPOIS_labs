#include "exceptions/DuplicateStation.h"

DuplicateStation::DuplicateStation(const std::string& message)
    : WeatherError(message) {}
