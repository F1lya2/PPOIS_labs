#include "exceptions/InvalidForecast.h"

InvalidForecast::InvalidForecast(const std::string& message)
    : WeatherError(message) {}
