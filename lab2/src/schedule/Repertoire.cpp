#include "schedule/Repertoire.h"
#include "exceptions/TheaterException.h"
#include <algorithm>

Repertoire::Repertoire(const std::string& venueName, std::size_t maximumShows)
    : venue(venueName), capacity(maximumShows) {
    if (capacity == 0) throw TheaterException("Repertoire capacity must be positive.");
}

void Repertoire::add(const Production& production) {
    if (!production.isPublished() || productions.size() >= capacity) throw TheaterException("Cannot add production to repertoire.", venue);
    const auto duplicate = std::any_of(productions.begin(), productions.end(), [&](const Production& existing) {
        return existing.getTitle() == production.getTitle();
    });
    if (duplicate) throw TheaterException("Production already in repertoire.", production.getTitle());
    productions.push_back(production);
}

bool Repertoire::retire(const std::string& title) {
    const auto found = std::find_if(productions.begin(), productions.end(), [&](const Production& production) {
        return production.getTitle() == title;
    });
    if (found == productions.end()) return false;
    productions.erase(found);
    return true;
}

std::vector<std::string> Repertoire::search(const std::string& query) const {
    std::vector<std::string> titles;
    for (const auto& production : productions) {
        if (production.matches(query)) titles.push_back(production.getTitle());
    }
    return titles;
}
