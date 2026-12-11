#ifndef GRID_SPACE_H
#define GRID_SPACE_H

struct Vec2
{
    double x = 0.0;
    double y = 0.0;
};

struct GridIndex
{
    int col = -1;
    int row = -1;
    bool isValid() const { return col >= 0 && row >= 0; }
};

//! Manages bidirectional conversion between 20x20 logical grid space [0, 19]^2
//! and window pixel space, preserving uniform aspect ratio across window resizes.
class GridSpace
{
public:
    static constexpr int kGridSize = 20;

    explicit GridSpace(double marginRatio = 0.06);

    void updateViewport(unsigned int canvasWidth, unsigned int canvasHeight);

    Vec2 pixelToGrid(double px, double py) const;
    Vec2 gridToPixel(double gx, double gy) const;
    double gridRadiusToPixel(double gridRadius) const;
    double pixelRadiusToGrid(double pixelRadius) const;

    //! Returns the grid index if pixel (px, py) is within hitRadiusFactor * cellSpacing of a dot.
    GridIndex hitTestNode(double px, double py, double hitRadiusFactor = 0.42) const;

    double cellSpacingPixels() const { return _cellSpacing; }

private:
    double _marginRatio;
    double _originX;
    double _originY;
    double _cellSpacing;
};

#endif // GRID_SPACE_H