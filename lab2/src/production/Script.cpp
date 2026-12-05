#include "production/Script.h"
#include "exceptions/TheaterException.h"
#include <algorithm>
#include <limits>

Script::Script(const Name& writer, int breakMinutes, int breakCount)
    : author(writer), intermissionMinutes(breakMinutes), intermissions(breakCount) {
    if (intermissionMinutes < 0 || intermissions < 0) throw TheaterException("Invalid intermission plan.");
}

const Name& Script::getAuthor() const { return author; }

void Script::appendScene(const Scene& scene) {
    if (containsScene(scene.getTitle())) throw TheaterException("Scene title already exists.", scene.getTitle());
    scenes.push_back(scene);
}

int Script::runningTime() const {
    long long total = static_cast<long long>(intermissionMinutes) * intermissions;
    for (const auto& scene : scenes) {
        total += scene.getDuration();
        if (total > std::numeric_limits<int>::max()) throw TheaterException("Script is too long.");
    }
    if (total > std::numeric_limits<int>::max()) throw TheaterException("Intermission plan is too long.");
    return static_cast<int>(total);
}

bool Script::containsScene(const std::string& title) const {
    return std::any_of(scenes.begin(), scenes.end(), [&](const Scene& scene) { return scene.getTitle() == title; });
}

bool Script::hasScenes() const { return !scenes.empty(); }

const Scene& Script::findScene(const std::string& title) const {
    for (const auto& scene : scenes) {
        if (scene.getTitle() == title) return scene;
    }
    throw TheaterException("Unknown scene: " + title);
}

const std::vector<Scene>& Script::getScenes() const { return scenes; }
