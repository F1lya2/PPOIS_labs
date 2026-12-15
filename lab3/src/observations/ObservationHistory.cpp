#include "observations/ObservationHistory.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidObservation.h"
#include "exceptions/MissingObservation.h"
#include <utility>

ObservationHistory::ObservationHistory(Location location, std::size_t capacity, int maxLookback)
    : location_(std::move(location)), capacity_(capacity), maxLookback_(maxLookback) {
    if (!(capacity >= 2 && inRange(maxLookback, 1, 168))) throw InvalidObservation("Invalid observation archive configuration.");
}

void ObservationHistory::add(const Observation& observation) {
    if (!observation.belongsTo(location_) || (!observations_.empty() && observations_.back().hour() >= observation.hour())) {
        throw InvalidObservation("Observation is out of order or belongs to another location.");
    }
    observations_.push_back(observation);
    if (observations_.size() > capacity_) observations_.erase(observations_.begin());
}

std::vector<Observation> ObservationHistory::recent(int asOf) const {
    std::vector<Observation> result;
    for (const auto& item : observations_) {
        if (item.isFresh(asOf, maxLookback_)) result.push_back(item);
    }
    return result;
}

const Observation& ObservationHistory::at(int hour) const {
    for (const auto& item : observations_) {
        if (item.hour() == hour) return item;
    }
    throw MissingObservation("No observation at that hour.");
}
