#pragma once

#include "exceptions/TheaterException.h"

/// An actor is unavailable for a scheduled date.
class ActorUnavailableException : public TheaterException {
private:
    std::string actorName;
    std::string date;

public:
    ActorUnavailableException(const std::string& name, const std::string& unavailableDate);
    const std::string& getActorName() const;
    const std::string& getDate() const;
};
