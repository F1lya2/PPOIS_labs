#include "production/Production.h"
#include "exceptions/TheaterException.h"

Production::Production(const std::string& name, const Genre& category, const AgeRestriction& minimumAge, const Script& text, const Cast& performers)
    : title(name), genre(category), ageRestriction(minimumAge), script(text), cast(performers), published(false) {
    if (title.empty()) throw TheaterException("Production title is required.");
}

const std::string& Production::getTitle() const { return title; }

bool Production::isPublished() const { return published; }

void Production::publish(const Date& premiere) {
    if (!script.hasScenes() || !cast.isReadyOn(premiere)) throw TheaterException("Production is not ready to publish.", title);
    script.runningTime();
    published = true;
}

int Production::requiredMinutes() const {
    return script.runningTime();
}

bool Production::isReadyOn(const Date& date) const {
    return published && cast.isReadyOn(date);
}

void Production::admit(const Spectator& spectator, const Date& date) const {
    ageRestriction.requireAge(spectator.ageOn(date));
}

bool Production::matches(const std::string& query) const {
    return !query.empty() && (title.find(query) != std::string::npos || genre.matchesQuery(query));
}

Cast& Production::getCast() { return cast; }
const Script& Production::getScript() const { return script; }
