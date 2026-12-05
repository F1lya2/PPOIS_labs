#pragma once

#include "infrastructure/Stage.h"
#include "infrastructure/Scenery.h"
#include "production/Scene.h"
#include <vector>

/** @brief Crew, stage and scenery prepared for a script scene.
 * @ingroup operations
 */
class StageSetup {
private:
    Stage stage;
    int crewSize;
    double limitPerPerson;
    std::vector<Scenery> installed;

public:
    StageSetup(const Stage& mainStage, int crew, double individualLimit);
    void install(const Scene& scene, Scenery scenery, double width, double depth);
    double weightFor(const Scene& scene) const;
    std::size_t strike(const Scene& scene);
};
