#include "reports/DailySummary.h"

DailySummary::DailySummary(const std::vector<ForecastPoint>& points)
    : temperatures_(points), rain_(points, 0.5), wind_(points), sampleCount_(points.size()) {}

const TemperatureRange& DailySummary::temperatures() const { return temperatures_; }

const RainAccumulator& DailySummary::rain() const { return rain_; }

const WindSummary& DailySummary::wind() const { return wind_; }

std::size_t DailySummary::sampleCount() const { return sampleCount_; }

bool DailySummary::hasFreezeThaw() const { return temperatures_.crosses(0); }

bool DailySummary::meetsOutdoorLimits(double maxGust, double maxExpectedRain) const { return wind_.meetsGustLimit(maxGust) && rain_.expectedMm() <= maxExpectedRain; }
