#include "production/Rehearsal.h"
#include "exceptions/TheaterException.h"
#include "exceptions/ActorUnavailableException.h"
#include <algorithm>

Rehearsal::Rehearsal(const Scene& scene, const TimeSlot& time)
    : sceneTitle(scene.getTitle()), slot(time), finished(false) {
    if (scene.getDuration() > time.getDuration()) throw TheaterException("Scene does not fit rehearsal time.", sceneTitle);
}

const TimeSlot& Rehearsal::getSlot() const { return slot; }

const std::string& Rehearsal::getSceneTitle() const { return sceneTitle; }

void Rehearsal::invite(const Actor& actor) {
    if (finished) throw TheaterException("Rehearsal is over.");
    const auto& date = slot.getDate();
    if (!actor.isAvailable(date)) throw ActorUnavailableException(actor.displayName(), date.toString());
    const auto duplicate = std::any_of(participants.begin(), participants.end(), [&](const Actor& existing) {
        return existing.getId() == actor.getId();
    });
    if (duplicate) throw TheaterException("Actor already invited.", actor.getId());
    participants.push_back(actor);
}

void Rehearsal::finish() {
    if (finished || participants.empty()) throw TheaterException("Only an unfinished rehearsal with participants can be completed.");
    finished = true;
}

int Rehearsal::creditedMinutes() const {
    return finished ? slot.getDuration() : 0;
}

const std::vector<Actor>& Rehearsal::getParticipants() const { return participants; }
