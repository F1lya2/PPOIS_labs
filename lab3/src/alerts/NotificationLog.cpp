#include "alerts/NotificationLog.h"
#include "core/WeatherMath.h"
#include "exceptions/InvalidAlert.h"
#include <algorithm>

NotificationLog::NotificationLog(std::size_t limit, int minSeverity)
    : limit_(limit), minSeverity_(minSeverity) {
    if (!(limit > 0 && inRange(minSeverity, 1, 3))) throw InvalidAlert("Invalid notification log settings.");
}

bool NotificationLog::delivered(const std::string& key) const { return std::find(deliveries_.begin(), deliveries_.end(), key) != deliveries_.end(); }

bool NotificationLog::record(const Subscription& subscription, const WeatherAlert& alert) {
    if (alert.severity() < minSeverity_ || !subscription.matches(alert)) return false;
    const auto key = subscription.deliveryKey(alert);
    if (delivered(key)) return false;
    deliveries_.push_back(key);
    if (deliveries_.size() > limit_) deliveries_.erase(deliveries_.begin());
    return true;
}
