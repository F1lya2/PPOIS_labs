#pragma once

#include "production/Actor.h"
#include "production/Role.h"

/** @brief Prepared substitute for a specific role.
 * @ingroup production
 */
class Understudy {
private:
    Actor understudy;
    Role role;
    int requiredMinutes;
    int trainedMinutes;

public:
    Understudy(const Actor& substitute, const Role& character, int trainingTarget);
    void creditTraining(int minutes);
    int remainingTraining() const;
    bool canReplaceOn(const Date& date) const;
};
