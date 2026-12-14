#pragma once


/** @brief Wind vector with sustained speed and gusts in kilometers per hour.
 * @ingroup core
 */
class Wind {
public:
    Wind(double speed, double direction, double gust);
    double speed() const;
    double direction() const;
    double gust() const;
    /** @brief Calculate the crosswind component relative to a bearing.
     */
    double crosswind(double bearing) const;
    /** @brief Apply a terrain or calibration speed multiplier.
     */
    Wind scaled(double factor) const;

private:
    double speed_;
    double direction_;
    double gust_;
};
