#pragma once

#include "forecast/ForecastPoint.h"
#include "core/ForecastWindow.h"
#include "core/Location.h"
#include <vector>

/** @brief Ordered forecast points for one location and issue hour.
 * @ingroup forecast
 */
class ForecastSeries {
public:
    ForecastSeries(Location location, int issuedAt, const ForecastWindow& window);
    const Location& location() const;
    int issuedAt() const;
    const ForecastWindow& window() const;
    const std::vector<ForecastPoint>& points() const;
    /** @brief Append a point in forecast order.
     */
    void add(const ForecastPoint& point);
    /** @brief Find a point at an exact hour.
     */
    const ForecastPoint& at(int hour) const;
    /** @brief Extract points within a window.
     */
    std::vector<ForecastPoint> slice(const ForecastWindow& window) const;

private:
    Location location_;
    int issuedAt_;
    ForecastWindow window_;
    std::vector<ForecastPoint> points_;
};
