#pragma once

#include "production/Scene.h"
#include "production/Actor.h"
#include "schedule/TimeSlot.h"
#include <vector>

/// Rehearsal for a scene in a scheduled slot.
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
    void invite(const Actor& actor);
    void finish();
    int creditedMinutes() const;
};
