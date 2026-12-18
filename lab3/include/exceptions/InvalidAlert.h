#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief A weather alert or notification rule is invalid.
 * @ingroup exceptions
 */
class InvalidAlert : public WeatherError {
public:
    explicit InvalidAlert(const std::string& message);
};
