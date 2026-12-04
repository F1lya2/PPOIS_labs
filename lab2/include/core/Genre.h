#pragma once

#include <string>

/// Classification of a stage production.
class Genre {
private:
    std::string title;
    std::string description;

public:
    Genre(const std::string& genreTitle, const std::string& genreDescription);
    const std::string& getTitle() const;
    const std::string& getDescription() const;

    bool matchesQuery(const std::string& query) const;
};
