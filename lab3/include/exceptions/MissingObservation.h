#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief The requested observation is missing or outdated.
 * @ingroup exceptions
 */
class MissingObservation : public WeatherError {
public:
    explicit MissingObservation(const std::string& message);
};
