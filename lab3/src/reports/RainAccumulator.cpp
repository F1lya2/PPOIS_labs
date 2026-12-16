#include "reports/RainAccumulator.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidMeasurement.h"
#include <algorithm>

RainAccumulator::RainAccumulator(const std::vector<ForecastPoint>& points, double threshold)
    : expectedMm_(0), maxProbability_(0), wetCount_(0) {
    if (!inRange(threshold, 0, 1)) throw InvalidMeasurement("Invalid wet-hour probability.");
    for (const auto& point : points) {
        const auto& rain = point.weather().precipitation();
        expectedMm_ += rain.expectedMm();
        maxProbability_ = std::max(maxProbability_, rain.probability());
        if (point.isWet(threshold)) ++wetCount_;
    }
}

double RainAccumulator::expectedMm() const { return expectedMm_; }

std::size_t RainAccumulator::wetCount() const { return wetCount_; }

bool RainAccumulator::reachesProbability(double threshold) const { return maxProbability_ >= threshold; }

double RainAccumulator::collectionLiters(double areaM2) const {
    if (!inRange(areaM2, 0, 1e6)) throw InvalidMeasurement("Invalid catchment area.");
    return expectedMm_ * areaM2;
}
