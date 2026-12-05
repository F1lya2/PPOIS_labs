#pragma once

#include "core/AgeRestriction.h"
#include "core/Genre.h"
#include "core/Spectator.h"
#include "production/Script.h"
#include "production/Cast.h"

/** @brief Staging of a script and its audience requirements.
 * @ingroup production
 */
class Production {
private:
    std::string title;
    Genre genre;
    AgeRestriction ageRestriction;
    Script script;
    Cast cast;
    bool published;

public:
    Production(const std::string& name, const Genre& category, const AgeRestriction& minimumAge, const Script& text, const Cast& performers);
    const std::string& getTitle() const;
    bool isPublished() const;
    void publish(const Date& premiere);
    int requiredMinutes() const;
    bool isReadyOn(const Date& date) const;
    void admit(const Spectator& spectator, const Date& date) const;
    bool matches(const std::string& query) const;
    Cast& getCast();
    const Script& getScript() const;
};
