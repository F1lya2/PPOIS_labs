#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief A forecast or forecast configuration violates a domain rule.
 * @ingroup exceptions
 */
class InvalidForecast : public WeatherError {
public:
    explicit InvalidForecast(const std::string& message);
};
