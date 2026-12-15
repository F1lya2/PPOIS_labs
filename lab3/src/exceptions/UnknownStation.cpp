#include "exceptions/UnknownStation.h"

UnknownStation::UnknownStation(const std::string& message)
    : WeatherError(message) {}
