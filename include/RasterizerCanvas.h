#ifndef RASTERIZER_CANVAS_H
#define RASTERIZER_CANVAS_H

#include "Canvas.h"
#include "GridSpace.h"
#include "GeometrySolver.h"

//! Problem 1: Interactive Circle Rasterizer with Inner/Outer Bounding Circles.
class RasterizerCanvas : public Canvas
{
public:
    RasterizerCanvas();
    ~RasterizerCanvas() override = default;

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMove(int x, int y) override;

private:
    void resetState();
    bool isPointHighlighted(int col, int row) const;

private:
    GridSpace _gridSpace;
    CircleModel _userCircle;
    RasterizedCircleResult _rasterResult;
    bool _isDragging = false;
    bool _isFinalized = false;
};

#endif // RASTERIZER_CANVAS_H