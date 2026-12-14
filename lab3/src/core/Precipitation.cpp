#include "core/Precipitation.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidMeasurement.h"
#include <utility>

Precipitation::Precipitation(double probability, double amountMm, std::string phase)
    : probability_(probability), amountMm_(amountMm), phase_(std::move(phase)) {
    if (!(inRange(probability, 0, 1) && inRange(amountMm, 0, 1000) && (phase_ == "rain" || phase_ == "snow" || phase_ == "none") && (phase_ != "none" || (amountMm == 0 && probability == 0)))) throw InvalidMeasurement("Invalid precipitation values or phase.");
}

double Precipitation::probability() const { return probability_; }

double Precipitation::amountMm() const { return amountMm_; }

const std::string& Precipitation::phase() const { return phase_; }

bool Precipitation::likely(double threshold) const { return phase_ != "none" && probability_ >= threshold; }

double Precipitation::expectedMm() const { return probability_ * amountMm_; }
