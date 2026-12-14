#include "core/Coordinate.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidCoordinate.h"
#include <algorithm>
#include <cmath>

Coordinate::Coordinate(double latitude, double longitude, double elevationM)
    : latitude_(latitude), longitude_(longitude), elevationM_(elevationM) {
    if (!(inRange(latitude, -90, 90) && inRange(longitude, -180, 180) && inRange(elevationM, -500, 9000))) throw InvalidCoordinate("Invalid latitude, longitude or elevation.");
}

double Coordinate::latitude() const { return latitude_; }

double Coordinate::longitude() const { return longitude_; }

double Coordinate::elevationM() const { return elevationM_; }

double Coordinate::distanceKm(const Coordinate& other) const {
    constexpr double earthRadiusKm = 6371.0;
    const double lat1 = radians(latitude_);
    const double lat2 = radians(other.latitude_);
    const double dLat = std::sin((lat2 - lat1) / 2);
    const double dLon = std::sin(radians(other.longitude_ - longitude_) / 2);
    const double haversine = dLat * dLat + std::cos(lat1) * std::cos(lat2) * dLon * dLon;
    return 2 * earthRadiusKm * std::asin(std::sqrt(std::clamp(haversine, 0.0, 1.0)));
}

double Coordinate::elevationDifference(const Coordinate& other) const { return other.elevationM_ - elevationM_; }
