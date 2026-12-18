#pragma once

#include "core/Coordinate.h"
#include <string>

/** @brief Named forecast location with a fixed UTC offset.
 * @ingroup core
 */
class Location {
public:
    Location(std::string id, std::string name, const Coordinate& coordinate, int utcOffset);
    const std::string& id() const;
    const std::string& name() const;
    const Coordinate& coordinate() const;
    /** @brief Match the ID or exact location name.
     */
    bool matches(const std::string& key) const;
    /** @brief Convert an absolute UTC hour to the local clock hour.
     */
    int localHour(int utcHour) const;

private:
    std::string id_;
    std::string name_;
    Coordinate coordinate_;
    int utcOffset_;
};
