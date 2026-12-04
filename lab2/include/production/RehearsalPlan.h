#pragma once

#include "production/Director.h"
#include <vector>

/// Rehearsal calendar and target amount of training.
class RehearsalPlan {
private:
    std::string production;
    int targetMinutes;
    std::vector<Rehearsal> rehearsals;

public:
    RehearsalPlan(const std::string& title, int minimumMinutes);
    void add(const Rehearsal& rehearsal);
    long long remainingMinutes() const;
    void completeOn(const TimeSlot& slot, Director& director);
};
