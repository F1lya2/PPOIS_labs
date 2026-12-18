#include "reports/DataCoverage.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include <algorithm>

DataCoverage::DataCoverage(const ForecastWindow& window, double minimumConfidence, std::size_t minimumSamples)
    : window_(window), minimumConfidence_(minimumConfidence), minimumSamples_(minimumSamples) {
    if (!(inRange(minimumConfidence, 0, 1) && minimumSamples > 0)) throw InvalidForecast("Invalid forecast coverage rules.");
}

std::vector<int> DataCoverage::missingHours(const ForecastSeries& series) const {
    std::vector<int> missing;
    for (const int hour : window_.hours()) {
        const auto& points = series.points();
        const bool present = std::any_of(points.begin(), points.end(), [&](const auto& point) {
            return point.hour() == hour && point.trusted(minimumConfidence_);
        });
        if (!present) missing.push_back(hour);
    }
    return missing;
}

bool DataCoverage::sufficient(const ForecastSeries& series) const { return window_.hours().size() - missingHours(series).size() >= minimumSamples_; }
