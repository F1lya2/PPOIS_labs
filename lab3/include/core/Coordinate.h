#pragma once


/** @brief Geographic position and elevation.
 * @ingroup core
 */
class Coordinate {
public:
    Coordinate(double latitude, double longitude, double elevationM);
    double latitude() const;
    double longitude() const;
    double elevationM() const;
    /** @brief Calculate great-circle distance in kilometers.
     */
    double distanceKm(const Coordinate& other) const;
    /** @brief Get signed elevation difference in meters.
     */
    double elevationDifference(const Coordinate& other) const;

private:
    double latitude_;
    double longitude_;
    double elevationM_;
};
