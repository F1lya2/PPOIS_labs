#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief Forecasts and observations cannot be matched for verification.
 * @ingroup exceptions
 */
class InvalidVerification : public WeatherError {
public:
    explicit InvalidVerification(const std::string& message);
};
