#include "exceptions/UnknownLocation.h"

UnknownLocation::UnknownLocation(const std::string& message)
    : WeatherError(message) {}
