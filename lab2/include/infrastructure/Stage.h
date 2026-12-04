#pragma once

/// Stage dimensions and withCurtain controls.
class Stage {
private:
    double width;
    double depth;
    bool hasCurtain;
    bool isCurtainOpen;

public:
    Stage(double stageWidth, double stageDepth, bool withCurtain);
    void openCurtain();
    void closeCurtain();
    bool getIsCurtainOpen() const;
    double getArea() const;

    bool canFit(double pieceWidth, double pieceDepth) const;
};
