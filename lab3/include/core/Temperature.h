#pragma once


/** @brief Temperature reading with reference and elevation adjustment.
 * @ingroup core
 */
class Temperature {
public:
    Temperature(double celsius, double reference, double lapseRate);
    double celsius() const;
    /** @brief Convert Celsius to Fahrenheit.
     */
    double fahrenheit() const;
    /** @brief Measure deviation from the reference temperature.
     */
    double anomaly() const;
    /** @brief Apply a bias and an elevation correction.
     */
    Temperature shifted(double celsiusDelta, double riseM) const;

private:
    double celsius_;
    double reference_;
    double lapseRate_;
};
