#pragma once

#include "production/Director.h"
#include <vector>

/** @brief Rehearsal calendar and target amount of training.
 * @ingroup production
 */
class RehearsalPlan {
private:
    std::string production;
    int targetMinutes;
    std::vector<Rehearsal> rehearsals;

public:
    RehearsalPlan(const std::string& title, int minimumMinutes);
    void add(const Rehearsal& rehearsal);
    long long remainingMinutes() const;
    /** @brief Complete the rehearsal in the matching slot through the director.
     */
    void completeOn(const TimeSlot& slot, Director& director);
    const std::vector<Rehearsal>& getRehearsals() const;
    /** @brief Find a rehearsal by its one-based number.
     */
    Rehearsal& at(int id);
};
