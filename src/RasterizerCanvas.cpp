#include "RasterizerCanvas.h"
#include <cmath>
#include <cstdlib>

namespace
{
    constexpr GLfloat kPointDiameter = 10.0f;
    constexpr GLfloat kThickPenWidth = 3.2f;
    constexpr GLfloat kThinPenWidth  = 1.2f;
}

RasterizerCanvas::RasterizerCanvas()
    : _gridSpace(0.06)
{
}

void RasterizerCanvas::resetState()
{
    _userCircle = CircleModel{};
    _rasterResult = RasterizedCircleResult{};
    _isDragging = false;
    _isFinalized = false;
}

bool RasterizerCanvas::isPointHighlighted(int col, int row) const
{
    for (const auto& idx : _rasterResult.highlightedPoints)
    {
        if (idx.col == col && idx.row == row)
        {
            return true;
        }
    }
    return false;
}

void RasterizerCanvas::display()
{
    clear();
    _gridSpace.updateViewport(_width, _height);

    // 1. Render 20x20 grid points (gray by default, blue when selected as nearest neighbors)
    for (int row = 0; row < GridSpace::kGridSize; ++row)
    {
        for (int col = 0; col < GridSpace::kGridSize; ++col)
        {
            const Vec2 px = _gridSpace.gridToPixel(col, row);
            if (_isFinalized && isPointHighlighted(col, row))
            {
                drawPoint(static_cast<GLfloat>(px.x), static_cast<GLfloat>(px.y),
                          kPointDiameter, 0, 60, 230);
            }
            else
            {
                drawPoint(static_cast<GLfloat>(px.x), static_cast<GLfloat>(px.y),
                          kPointDiameter, 175, 175, 175);
            }
        }
    }

    // 2. Render active drag circle or finalized rasterization circles
    if (_userCircle.valid && _userCircle.radius > 0.0)
    {
        const Vec2 centerPx = _gridSpace.gridToPixel(_userCircle.center.x, _userCircle.center.y);
        const GLfloat radiusPx = static_cast<GLfloat>(_gridSpace.gridRadiusToPixel(_userCircle.radius));

        if (_isDragging)
        {
            // Live rubber-band preview while dragging
            drawCircle(static_cast<GLfloat>(centerPx.x), static_cast<GLfloat>(centerPx.y),
                       radiusPx, kThinPenWidth, 0, 100, 220);
        }
        else if (_isFinalized && _rasterResult.valid)
        {
            // Original user circle in thick blue
            drawCircle(static_cast<GLfloat>(centerPx.x), static_cast<GLfloat>(centerPx.y),
                       radiusPx, kThickPenWidth, 0, 50, 210);

            // Inner and outer bounding circles in thin red
            const GLfloat innerPx = static_cast<GLfloat>(_gridSpace.gridRadiusToPixel(_rasterResult.innerRadius));
            const GLfloat outerPx = static_cast<GLfloat>(_gridSpace.gridRadiusToPixel(_rasterResult.outerRadius));

            if (innerPx > 0.5f)
            {
                drawCircle(static_cast<GLfloat>(centerPx.x), static_cast<GLfloat>(centerPx.y),
                           innerPx, kThinPenWidth, 225, 25, 25);
            }
            if (outerPx > 0.5f)
            {
                drawCircle(static_cast<GLfloat>(centerPx.x), static_cast<GLfloat>(centerPx.y),
                           outerPx, kThinPenWidth, 225, 25, 25);
            }
        }
    }

    swapBuffers();
}

void RasterizerCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
    {
        return;
    }

    _gridSpace.updateViewport(_width, _height);

    if (state == GLUT_DOWN)
    {
        // Reset previous state and anchor the exact floating-point logical center
        resetState();
        _userCircle.center = _gridSpace.pixelToGrid(x, y);
        _userCircle.radius = 0.0;
        _userCircle.valid = true;
        _isDragging = true;
    }
    else if (state == GLUT_UP && _isDragging)
    {
        const Vec2 currentGrid = _gridSpace.pixelToGrid(x, y);
        _userCircle.radius = std::hypot(currentGrid.x - _userCircle.center.x,
                                        currentGrid.y - _userCircle.center.y);
        _isDragging = false;

        if (_userCircle.radius > 0.05)
        {
            _rasterResult = GeometrySolver::rasterizeCircle(_userCircle, GridSpace::kGridSize);
            _isFinalized = _rasterResult.valid;
        }
        else
        {
            resetState();
        }
    }

    refresh();
}

void RasterizerCanvas::onMouseMove(int x, int y)
{
    if (!_isDragging)
    {
        return;
    }

    _gridSpace.updateViewport(_width, _height);
    const Vec2 currentGrid = _gridSpace.pixelToGrid(x, y);
    _userCircle.radius = std::hypot(currentGrid.x - _userCircle.center.x,
                                    currentGrid.y - _userCircle.center.y);
    refresh();
}

void RasterizerCanvas::onKeyboard(unsigned char key, int /*x*/, int /*y*/)
{
    switch (key)
    {
    case 'c':
    case 'C':
        resetState();
        refresh();
        break;
    case 27: // ESC
        std::exit(0);
        break;
    default:
        break;
    }
}