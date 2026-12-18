#include "forecast/EnsembleForecast.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidForecast.h"
#include "exceptions/MissingForecast.h"

EnsembleForecast::EnsembleForecast(std::size_t limit, double minConfidence)
    : limit_(limit), minConfidence_(minConfidence) {
    if (!(limit > 0 && inRange(minConfidence, 0, 1))) throw InvalidForecast("Invalid ensemble configuration.");
}

void EnsembleForecast::add(const EnsembleMember& member) {
    if (members_.size() >= limit_) throw InvalidForecast("Ensemble capacity reached.");
    for (const auto& existing : members_) {
        if (existing.name() == member.name() || existing.series().location().id() != member.series().location().id()) {
            throw InvalidForecast("Ensemble member has a duplicate name or different location.");
        }
    }
    members_.push_back(member);
}

double EnsembleForecast::meanTemperature(int hour) const {
    double sum = 0;
    double weights = 0;
    for (const auto& member : members_) {
        const double weight = member.effectiveWeight(hour, minConfidence_);
        if (weight == 0) continue;
        sum += member.weightedTemperature(hour);
        weights += weight;
    }
    if (weights == 0) throw MissingForecast("No qualified ensemble member.");
    return sum / weights;
}
