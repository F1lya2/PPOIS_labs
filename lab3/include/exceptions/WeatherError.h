#pragma once

#include <stdexcept>
#include <string>

/** @brief Base type for weather domain errors.
 * @ingroup exceptions
 */
class WeatherError : public std::runtime_error {
public:
    explicit WeatherError(const std::string& message);
};
