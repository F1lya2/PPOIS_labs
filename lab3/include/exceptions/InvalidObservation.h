#pragma once

#include "exceptions/WeatherError.h"
#include <string>

/** @brief An observation cannot be accepted by its station or data archive.
 * @ingroup exceptions
 */
class InvalidObservation : public WeatherError {
public:
    explicit InvalidObservation(const std::string& message);
};
