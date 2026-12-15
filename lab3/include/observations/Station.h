#pragma once

#include "core/ForecastWindow.h"
#include "core/Location.h"
#include "observations/Observation.h"
#include "observations/SensorCheck.h"
#include <cstddef>
#include <string>
#include <vector>

/** @brief A local observing station with a bounded history.
 * @ingroup observations
 */
class Station {
public:
    Station(std::string id, Location location, std::size_t capacity);
    const std::string& id() const;
    const Location& location() const;
    bool active() const;
    void setActive(bool active);
    /** @brief Validate and store a new chronological observation.
     */
    void record(const Observation& observation, const SensorCheck& check);
    /** @brief Get the most recently recorded observation.
     */
    const Observation& latest() const;
    /** @brief Select observations inside an interval.
     */
    std::vector<Observation> within(const ForecastWindow& window) const;

private:
    std::string id_;
    Location location_;
    bool active_;
    std::size_t capacity_;
    std::vector<Observation> readings_;
};
