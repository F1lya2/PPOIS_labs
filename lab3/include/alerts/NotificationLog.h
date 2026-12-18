#pragma once

#include "alerts/Subscription.h"
#include "alerts/WeatherAlert.h"
#include <cstddef>
#include <string>
#include <vector>

/** @brief Bounded in-memory log of simulated warning deliveries.
 * @ingroup alerts
 */
class NotificationLog {
public:
    NotificationLog(std::size_t limit, int minSeverity);
    /** @brief Check whether a notification was already recorded.
     */
    bool delivered(const std::string& key) const;
    /** @brief Record an eligible notification once per subscriber and alert.
     */
    bool record(const Subscription& subscription, const WeatherAlert& alert);

private:
    std::vector<std::string> deliveries_;
    std::size_t limit_;
    int minSeverity_;
};
