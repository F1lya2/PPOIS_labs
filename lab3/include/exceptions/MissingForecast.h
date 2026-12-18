#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief The requested forecast or forecast point is unavailable.
 * @ingroup exceptions
 */
class MissingForecast : public WeatherError {
public:
    explicit MissingForecast(const std::string& message);
};
