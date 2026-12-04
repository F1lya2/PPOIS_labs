#pragma once

#include <string>

/** @brief Classification of a stage production.
 * @ingroup core
 */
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
