#include "exceptions/MissingForecast.h"

MissingForecast::MissingForecast(const std::string& message)
    : WeatherError(message) {}
