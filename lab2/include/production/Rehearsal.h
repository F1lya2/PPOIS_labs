#pragma once

#include "production/Scene.h"
#include "production/Actor.h"
#include "schedule/TimeSlot.h"
#include <vector>

/** @brief Rehearsal for a scene in a scheduled slot.
 * @ingroup production
 */
class Rehearsal {
private:
    std::string sceneTitle;
    TimeSlot slot;
    std::vector<Actor> participants;
    bool finished;

public:
    Rehearsal(const Scene& scene, const TimeSlot& time);
    const TimeSlot& getSlot() const;
    const std::string& getSceneTitle() const;
    /** @brief Add a performer who is available at the scheduled rehearsal date.
     */
    void invite(const Actor& actor);
    void finish();
    int creditedMinutes() const;
    const std::vector<Actor>& getParticipants() const;
};
