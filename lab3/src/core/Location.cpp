#include "core/Location.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidCoordinate.h"
#include <utility>

Location::Location(std::string id, std::string name, const Coordinate& coordinate, int utcOffset)
    : id_(std::move(id)), name_(std::move(name)), coordinate_(coordinate), utcOffset_(utcOffset) {
    if (!(!id_.empty() && !name_.empty() && inRange(utcOffset_, -12, 14))) throw InvalidCoordinate("Invalid location name, ID or UTC offset.");
}

const std::string& Location::id() const { return id_; }

const std::string& Location::name() const { return name_; }

const Coordinate& Location::coordinate() const { return coordinate_; }

bool Location::matches(const std::string& key) const { return id_ == key || name_ == key; }

int Location::localHour(int utcHour) const { return ((utcHour % 24 + utcOffset_) % 24 + 24) % 24; }
