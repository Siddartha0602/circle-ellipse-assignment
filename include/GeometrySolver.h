#ifndef GEOMETRY_SOLVER_H
#define GEOMETRY_SOLVER_H

#include "GridSpace.h"
#include <vector>

struct CircleModel
{
    Vec2 center;
    double radius = 0.0;
    bool valid = false;
};

struct RasterizedCircleResult
{
    std::vector<GridIndex> highlightedPoints;
    double innerRadius = 0.0;
    double outerRadius = 0.0;
    bool valid = false;
};

struct EllipseModel
{
    Vec2 center;
    double semiMajor = 0.0;
    double semiMinor = 0.0;
    double angleRad = 0.0;
    bool valid = false;
};

class GeometrySolver
{
public:
    //! Problem 1: Identifies grid points within +/- 0.5 grid units of the circle boundary
    //! and computes the concentric inner and outer bounding circle radii.
    static RasterizedCircleResult rasterizeCircle(const CircleModel& circle, int gridSize);

    //! Problem 2: Computes the geometric least-squares best-fit circle using
    //! Kasa algebraic initialization followed by Gauss-Newton Euclidean refinement.
    static CircleModel fitBestCircle(const std::vector<Vec2>& points);

    //! Extra Credit: Computes the guaranteed-ellipse best fit using Fitzgibbon's
    //! Direct Least-Squares Conic Fitting (4AC - B^2 = 1) and eigen-decomposition.
    static EllipseModel fitBestEllipse(const std::vector<Vec2>& points);
};

#endif // GEOMETRY_SOLVER_H