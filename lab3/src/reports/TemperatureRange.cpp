#include "reports/TemperatureRange.h"
#include "core/Temperature.h"
#include "exceptions/MissingForecast.h"
#include <algorithm>

TemperatureRange::TemperatureRange(const std::vector<ForecastPoint>& points)
    : min_(0), max_(0), mean_(0), count_(points.size()) {
    if (points.empty()) throw MissingForecast("Temperature range requires forecast points.");
    min_ = max_ = points.front().weather().air().temperature().celsius();
    for (const auto& point : points) {
        const auto temperature = point.weather().air().temperature().celsius();
        min_ = std::min(min_, temperature);
        max_ = std::max(max_, temperature);
        mean_ += temperature / static_cast<double>(count_);
    }
}

double TemperatureRange::min() const { return min_; }

double TemperatureRange::max() const { return max_; }

double TemperatureRange::mean() const { return mean_; }

double TemperatureRange::amplitude() const { return max_ - min_; }

bool TemperatureRange::crosses(double threshold) const { return min_ < threshold && max_ >= threshold; }
