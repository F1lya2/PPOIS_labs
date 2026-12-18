#include "alerts/Subscription.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidAlert.h"
#include <utility>

Subscription::Subscription(std::string subscriber, Location location, std::string category, int minimum)
    : subscriber_(std::move(subscriber)), location_(std::move(location)), category_(std::move(category)), minimum_(minimum) {
    if (!(!subscriber_.empty() && inRange(minimum, 1, 3))) throw InvalidAlert("Invalid subscription settings.");
}

bool Subscription::matches(const WeatherAlert& alert) const {
    return location_.id() == alert.location().id() && alert.severity() >= minimum_
        && (category_.empty() || category_ == alert.category());
}

std::string Subscription::deliveryKey(const WeatherAlert& alert) const { return subscriber_ + ":" + alert.key(); }
