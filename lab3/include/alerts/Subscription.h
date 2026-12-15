#pragma once

#include "core/Location.h"
#include "alerts/WeatherAlert.h"
#include <string>

/** @brief A subscriber filter for a location and warning severity.
 * @ingroup alerts
 */
class Subscription {
public:
    Subscription(std::string subscriber, Location location, std::string category, int minimum);
    /** @brief Match a warning to a location, severity and optional category.
     */
    bool matches(const WeatherAlert& alert) const;
    /** @brief Construct a subscriber-specific notification key.
     */
    std::string deliveryKey(const WeatherAlert& alert) const;

private:
    std::string subscriber_;
    Location location_;
    std::string category_;
    int minimum_;
};
