#include "forecast/Climatology.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include <cmath>
#include <utility>

Climatology::Climatology(Location location, double dailyMean, double amplitude, int peakHour)
    : location_(std::move(location)), dailyMean_(dailyMean), amplitude_(amplitude), peakHour_(peakHour) {
    if (!(inRange(dailyMean, -90, 60) && inRange(amplitude, 0, 20) && inRange(peakHour, 0, 23))) throw InvalidForecast("Invalid climatology reference.");
}

double Climatology::temperatureAt(int utcHour) const {
    const int local = location_.localHour(utcHour);
    return dailyMean_ + amplitude_ * std::cos(radians((local - peakHour_) * 15.0));
}

double Climatology::anomaly(const ForecastPoint& point) const { return point.weather().air().temperature().celsius() - temperatureAt(point.hour()); }
