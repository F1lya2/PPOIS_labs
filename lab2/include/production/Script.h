#pragma once

#include "core/Name.h"
#include "production/Scene.h"
#include <vector>

/// Ordered scenes, author and intermissions.
class Script {
private:
    Name author;
    std::vector<Scene> scenes;
    int intermissionMinutes;
    int intermissions;

public:
    Script(const Name& writer, int breakMinutes, int breakCount);
    const Name& getAuthor() const;
    void appendScene(const Scene& scene);
    int runningTime() const;
    bool containsScene(const std::string& title) const;
    bool hasScenes() const;
};
