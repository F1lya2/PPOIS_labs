#pragma once

#include "production/Production.h"
#include <vector>

/** @brief Venue repertoire with a bounded number of productions.
 * @ingroup schedule
 */
class Repertoire {
private:
    std::string venue;
    std::vector<Production> productions;
    std::size_t capacity;

public:
    Repertoire(const std::string& venueName, std::size_t maximumShows);
    void add(const Production& production);
    bool retire(const std::string& title);
    std::vector<std::string> search(const std::string& query) const;
};
