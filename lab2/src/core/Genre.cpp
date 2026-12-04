#include "core/Genre.h"

Genre::Genre(const std::string& genreTitle, const std::string& genreDescription) : title(genreTitle), description(genreDescription) {}
const std::string& Genre::getTitle() const { return title; }
const std::string& Genre::getDescription() const { return description; }

bool Genre::matchesQuery(const std::string& query) const {
    return !query.empty() && (title.find(query) != std::string::npos || description.find(query) != std::string::npos);
}
