#include "infrastructure/Stage.h"
#include "exceptions/TheaterException.h"
#include <cmath>

Stage::Stage(double stageWidth, double stageDepth, bool withCurtain)
    : width(stageWidth), depth(stageDepth), hasCurtain(withCurtain), isCurtainOpen(false) {
    if (!std::isfinite(width * depth) || width <= 0 || depth <= 0) throw TheaterException("Invalid stage dimensions.");
}
void Stage::openCurtain() { if (hasCurtain) isCurtainOpen = true; }
void Stage::closeCurtain() { if (hasCurtain) isCurtainOpen = false; }
bool Stage::getIsCurtainOpen() const { return isCurtainOpen; }
double Stage::getArea() const { return width * depth; }

bool Stage::canFit(double pieceWidth, double pieceDepth) const {
    return pieceWidth > 0 && pieceDepth > 0 && pieceWidth <= width && pieceDepth <= depth;
}
