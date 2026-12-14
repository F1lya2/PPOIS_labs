#pragma once

#include <vector>

/** @brief Inclusive interval on the simulation clock.
 * @ingroup core
 */
class ForecastWindow {
public:
    ForecastWindow(int first, int last, int step);
    int first() const;
    int last() const;
    /** @brief Check membership in the inclusive time window.
     */
    bool contains(int hour) const;
    /** @brief List forecast sample times.
     */
    std::vector<int> hours() const;

private:
    int first_;
    int last_;
    int step_;
};
