#include "operations/StageSetup.h"
#include "exceptions/TheaterException.h"
#include <algorithm>
#include <cmath>
#include <utility>

StageSetup::StageSetup(const Stage& mainStage, int crew, double individualLimit)
    : stage(mainStage), crewSize(crew), limitPerPerson(individualLimit) {
    if (crew <= 0 || !std::isfinite(individualLimit) || individualLimit <= 0) throw TheaterException("Invalid stage crew capacity.");
}

void StageSetup::install(const Scene& scene, Scenery scenery, double width, double depth) {
    if (!stage.canFit(width, depth) || !scenery.canBeHandledBy(crewSize, limitPerPerson)) {
        throw TheaterException("Stage or crew cannot accommodate scenery.", scene.getTitle());
    }
    scenery.setScene(scene.getTitle());
    installed.push_back(std::move(scenery));
}

double StageSetup::weightFor(const Scene& scene) const {
    double weight = 0;
    for (const auto& item : installed) {
        if (item.isSetFor(scene.getTitle())) weight += item.getWeight();
    }
    return weight;
}

std::size_t StageSetup::strike(const Scene& scene) {
    const auto previous = installed.size();
    const auto retained = std::remove_if(installed.begin(), installed.end(), [&](const Scenery& scenery) {
        return scenery.isSetFor(scene.getTitle());
    });
    installed.erase(retained, installed.end());
    return previous - installed.size();
}
