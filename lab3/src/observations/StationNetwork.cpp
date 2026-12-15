#include "observations/StationNetwork.h"
#include "core/WeatherMath.h"
#include "exceptions/DuplicateStation.h"
#include "exceptions/InvalidCoordinate.h"
#include "exceptions/InvalidObservation.h"
#include "exceptions/UnknownStation.h"

StationNetwork::StationNetwork(std::size_t limit, double radiusKm)
    : limit_(limit), radiusKm_(radiusKm) {
    if (!(limit > 0 && inRange(radiusKm, 0, 20000))) throw InvalidCoordinate("Invalid station network capacity or radius.");
}

void StationNetwork::add(const Station& station) {
    if (stations_.count(station.id())) throw DuplicateStation("Duplicate station ID.");
    if (stations_.size() >= limit_) throw InvalidObservation("Station network is full.");
    stations_.emplace(station.id(), station);
}

Station& StationNetwork::find(const std::string& id) {
    const auto match = stations_.find(id);
    if (match == stations_.end()) throw UnknownStation("Unknown station: " + id);
    return match->second;
}

std::vector<const Station*> StationNetwork::nearby(const Location& location) const {
    std::vector<const Station*> result;
    for (const auto& entry : stations_) {
        const auto& station = entry.second;
        if (station.active() && station.location().coordinate().distanceKm(location.coordinate()) <= radiusKm_) {
            result.push_back(&station);
        }
    }
    return result;
}
