#include "exceptions/ActorUnavailableException.h"

ActorUnavailableException::ActorUnavailableException(const std::string& name, const std::string& unavailableDate)
    : TheaterException("Актер " + name + " недоступен " + unavailableDate), actorName(name), date(unavailableDate) {}
const std::string& ActorUnavailableException::getActorName() const { return actorName; }
const std::string& ActorUnavailableException::getDate() const { return date; }
