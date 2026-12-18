#include "core/Wind.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidMeasurement.h"
#include <cmath>

Wind::Wind(double speed, double direction, double gust)
    : speed_(speed), direction_(direction), gust_(gust) {
    if (!(inRange(speed, 0, 400) && inRange(direction, 0, 360) && inRange(gust, speed, 500))) throw InvalidMeasurement("Invalid wind speed, direction or gust.");
}

double Wind::speed() const { return speed_; }

double Wind::direction() const { return direction_; }

double Wind::gust() const { return gust_; }

double Wind::crosswind(double bearing) const { return std::abs(speed_ * std::sin(radians(direction_ - bearing))); }

Wind Wind::scaled(double factor) const { return Wind(speed_ * factor, direction_, gust_ * factor); }
