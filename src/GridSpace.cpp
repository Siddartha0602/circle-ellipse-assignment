#include "GridSpace.h"
#include <algorithm>
#include <cmath>

GridSpace::GridSpace(double marginRatio)
    : _marginRatio(marginRatio)
    , _originX(0.0)
    , _originY(0.0)
    , _cellSpacing(1.0)
{
}

void GridSpace::updateViewport(unsigned int canvasWidth, unsigned int canvasHeight)
{
    const double minDim = static_cast<double>(std::min(canvasWidth, canvasHeight));
    const double margin = minDim * _marginRatio;
    const double usableSpan = std::max(1.0, minDim - 2.0 * margin);

    _cellSpacing = usableSpan / static_cast<double>(kGridSize - 1);
    const double gridPixelSpan = _cellSpacing * static_cast<double>(kGridSize - 1);

    _originX = (static_cast<double>(canvasWidth) - gridPixelSpan) * 0.5;
    _originY = (static_cast<double>(canvasHeight) - gridPixelSpan) * 0.5;
}

Vec2 GridSpace::pixelToGrid(double px, double py) const
{
    return {
        (px - _originX) / _cellSpacing,
        (py - _originY) / _cellSpacing
    };
}

Vec2 GridSpace::gridToPixel(double gx, double gy) const
{
    return {
        _originX + gx * _cellSpacing,
        _originY + gy * _cellSpacing
    };
}

double GridSpace::gridRadiusToPixel(double gridRadius) const
{
    return gridRadius * _cellSpacing;
}

double GridSpace::pixelRadiusToGrid(double pixelRadius) const
{
    return pixelRadius / _cellSpacing;
}

GridIndex GridSpace::hitTestNode(double px, double py, double hitRadiusFactor) const
{
    const Vec2 g = pixelToGrid(px, py);
    const int nearestCol = static_cast<int>(std::lround(g.x));
    const int nearestRow = static_cast<int>(std::lround(g.y));

    if (nearestCol < 0 || nearestCol >= kGridSize || nearestRow < 0 || nearestRow >= kGridSize)
    {
        return { -1, -1 };
    }

    const double dx = g.x - static_cast<double>(nearestCol);
    const double dy = g.y - static_cast<double>(nearestRow);
    const double distSq = dx * dx + dy * dy;

    if (distSq <= hitRadiusFactor * hitRadiusFactor)
    {
        return { nearestCol, nearestRow };
    }
    return { -1, -1 };
}