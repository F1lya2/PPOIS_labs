#include "exceptions/InvalidMeasurement.h"

InvalidMeasurement::InvalidMeasurement(const std::string& message)
    : WeatherError(message) {}
