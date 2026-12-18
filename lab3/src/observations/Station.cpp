#include "observations/Station.h"
#include "exceptions/InvalidObservation.h"
#include "exceptions/MissingObservation.h"
#include <utility>

Station::Station(std::string id, Location location, std::size_t capacity)
    : id_(std::move(id)), location_(std::move(location)), active_(true), capacity_(capacity) {
    if (!(!id_.empty() && capacity > 0)) throw InvalidObservation("Invalid station ID or history capacity.");
}

const std::string& Station::id() const { return id_; }

const Location& Station::location() const { return location_; }

bool Station::active() const { return active_; }

void Station::setActive(bool active) { active_ = active; }

void Station::record(const Observation& observation, const SensorCheck& check) {
    if (!active_ || observation.stationId() != id_ || !observation.belongsTo(location_)) {
        throw InvalidObservation("Station cannot accept this observation.");
    }
    if (!readings_.empty() && readings_.back().hour() >= observation.hour()) {
        throw InvalidObservation("Observation must be newer than the current reading.");
    }
    check.validate(observation);
    readings_.push_back(observation);
    if (readings_.size() > capacity_) readings_.erase(readings_.begin());
}

const Observation& Station::latest() const {
    if (readings_.empty()) throw MissingObservation("Station has no observations.");
    return readings_.back();
}

std::vector<Observation> Station::within(const ForecastWindow& window) const {
    std::vector<Observation> selected;
    for (const auto& item : readings_) {
        if (window.contains(item.hour())) selected.push_back(item);
    }
    return selected;
}
