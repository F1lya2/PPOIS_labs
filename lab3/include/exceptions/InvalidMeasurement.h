#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief A weather measurement is nonfinite or outside its accepted range.
 * @ingroup exceptions
 */
class InvalidMeasurement : public WeatherError {
public:
    explicit InvalidMeasurement(const std::string& message);
};
