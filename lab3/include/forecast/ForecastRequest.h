#pragma once

#include "core/ForecastWindow.h"
#include "core/Location.h"
#include <string>

/** @brief A location, issue hour and requested forecast interval.
 * @ingroup forecast
 */
class ForecastRequest {
public:
    ForecastRequest(Location location, int issuedAt, const ForecastWindow& window);
    const Location& location() const;
    int issuedAt() const;
    const ForecastWindow& window() const;
    /** @brief Calculate forecast lead time.
     */
    int leadHours(int hour) const;
    /** @brief Build a label for the requested interval.
     */
    std::string key() const;

private:
    Location location_;
    int issuedAt_;
    ForecastWindow window_;
};
