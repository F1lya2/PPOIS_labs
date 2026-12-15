#include "exceptions/WeatherError.h"

WeatherError::WeatherError(const std::string& message)
    : std::runtime_error(message) {}
