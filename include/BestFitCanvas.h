#ifndef BEST_FIT_CANVAS_H
#define BEST_FIT_CANVAS_H

#include "Canvas.h"
#include "GridSpace.h"
#include "GeometrySolver.h"
#include <array>

//! Problem 2 & Extra Credit: Interactive Point Selection with Best-Fit Circle & Ellipse.
class BestFitCanvas : public Canvas
{
public:
    BestFitCanvas();
    ~BestFitCanvas() override = default;

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void clearAll();
    std::vector<Vec2> collectSelectedPoints() const;

private:
    GridSpace _gridSpace;
    std::array<std::array<bool, GridSpace::kGridSize>, GridSpace::kGridSize> _selected{};
    CircleModel _fittedCircle;
    EllipseModel _fittedEllipse;
    bool _showCircle = false;
    bool _showEllipse = false;
};

#endif // BEST_FIT_CANVAS_H