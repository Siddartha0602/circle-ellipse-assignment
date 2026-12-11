#include "GeometrySolver.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace
{
    constexpr double kEpsilon = 1e-10;

    // Solves a 3x3 linear system A * x = b using Gaussian elimination with partial pivoting.
    bool solveLinear3x3(double A[3][3], double b[3], double x[3])
    {
        for (int col = 0; col < 3; ++col)
        {
            int pivotRow = col;
            double maxVal = std::fabs(A[col][col]);
            for (int row = col + 1; row < 3; ++row)
            {
                const double val = std::fabs(A[row][col]);
                if (val > maxVal)
                {
                    maxVal = val;
                    pivotRow = row;
                }
            }
            if (maxVal < kEpsilon)
            {
                return false;
            }
            if (pivotRow != col)
            {
                for (int k = col; k < 3; ++k)
                {
                    std::swap(A[col][k], A[pivotRow][k]);
                }
                std::swap(b[col], b[pivotRow]);
            }
            for (int row = col + 1; row < 3; ++row)
            {
                const double factor = A[row][col] / A[col][col];
                for (int k = col; k < 3; ++k)
                {
                    A[row][k] -= factor * A[col][k];
                }
                b[row] -= factor * b[col];
            }
        }

        for (int row = 2; row >= 0; --row)
        {
            double sum = b[row];
            for (int col = row + 1; col < 3; ++col)
            {
                sum -= A[row][col] * x[col];
            }
            x[row] = sum / A[row][row];
        }
        return true;
    }

    // Inverts a 3x3 matrix. Returns false if singular.
    bool invert3x3(const double M[3][3], double inv[3][3])
    {
        const double det =
            M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) -
            M[0][1] * (M[1][0] * M[2][2] - M[1][2] * M[2][0]) +
            M[0][2] * (M[1][0] * M[2][1] - M[1][1] * M[2][0]);

        if (std::fabs(det) < 1e-12)
        {
            return false;
        }
        const double invDet = 1.0 / det;

        inv[0][0] =  (M[1][1] * M[2][2] - M[1][2] * M[2][1]) * invDet;
        inv[0][1] = -(M[0][1] * M[2][2] - M[0][2] * M[2][1]) * invDet;
        inv[0][2] =  (M[0][1] * M[1][2] - M[0][2] * M[1][1]) * invDet;

        inv[1][0] = -(M[1][0] * M[2][2] - M[1][2] * M[2][0]) * invDet;
        inv[1][1] =  (M[0][0] * M[2][2] - M[0][2] * M[2][0]) * invDet;
        inv[1][2] = -(M[0][0] * M[1][2] - M[0][2] * M[1][0]) * invDet;

        inv[2][0] =  (M[1][0] * M[2][1] - M[1][1] * M[2][0]) * invDet;
        inv[2][1] = -(M[0][0] * M[2][1] - M[0][1] * M[2][0]) * invDet;
        inv[2][2] =  (M[0][0] * M[1][1] - M[0][1] * M[1][0]) * invDet;
        return true;
    }

    // Computes real eigenvalues and right eigenvectors of a general 3x3 matrix
    // using shifted QR iteration with inverse iteration for eigenvectors.
    void eigen3x3General(const double M[3][3], double eigVals[3], double eigVecs[3][3])
    {
        double H[3][3];
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                H[i][j] = M[i][j];

        // QR iteration to bring H to upper quasi-triangular (Schur) form
        for (int iter = 0; iter < 80; ++iter)
        {
            // Givens rotations for 3x3 QR factorization
            double Q[3][3] = { {1, 0, 0}, {0, 1, 0}, {0, 0, 1} };
            for (int k = 0; k < 2; ++k)
            {
                const double a = H[k][k];
                const double b = H[k + 1][k];
                const double r = std::hypot(a, b);
                if (r > 1e-15)
                {
                    const double c = a / r;
                    const double s = -b / r;
                    // Apply G to H from left
                    for (int j = 0; j < 3; ++j)
                    {
                        const double t1 = c * H[k][j] - s * H[k + 1][j];
                        const double t2 = s * H[k][j] + c * H[k + 1][j];
                        H[k][j] = t1;
                        H[k + 1][j] = t2;
                    }
                    // Accumulate Q^T
                    for (int j = 0; j < 3; ++j)
                    {
                        const double t1 = c * Q[k][j] - s * Q[k + 1][j];
                        const double t2 = s * Q[k][j] + c * Q[k + 1][j];
                        Q[k][j] = t1;
                        Q[k + 1][j] = t2;
                    }
                }
            }
            // Multiply R * Q
            double nextH[3][3] = {};
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    for (int k = 0; k < 3; ++k)
                        nextH[i][j] += H[i][k] * Q[j][k]; // Q is stored as Q^T

            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j)
                    H[i][j] = nextH[i][j];
        }

        for (int i = 0; i < 3; ++i)
        {
            eigVals[i] = H[i][i];
        }

        // Compute eigenvector for each real eigenvalue via nullspace of (M - lambda * I)
        for (int idx = 0; idx < 3; ++idx)
        {
            const double lam = eigVals[idx];
            double A[3][3] = {
                { M[0][0] - lam, M[0][1],       M[0][2]       },
                { M[1][0],       M[1][1] - lam, M[1][2]       },
                { M[2][0],       M[2][1],       M[2][2] - lam }
            };

            // Cross products of rows of (M - lambda*I) give a vector in the nullspace
            double r0xr1[3] = {
                A[0][1] * A[1][2] - A[0][2] * A[1][1],
                A[0][2] * A[1][0] - A[0][0] * A[1][2],
                A[0][0] * A[1][1] - A[0][1] * A[1][0]
            };
            double r0xr2[3] = {
                A[0][1] * A[2][2] - A[0][2] * A[2][1],
                A[0][2] * A[2][0] - A[0][0] * A[2][2],
                A[0][0] * A[2][1] - A[0][1] * A[2][0]
            };
            double r1xr2[3] = {
                A[1][1] * A[2][2] - A[1][2] * A[2][1],
                A[1][2] * A[2][0] - A[1][0] * A[2][2],
                A[1][0] * A[2][1] - A[1][1] * A[2][0]
            };

            const double n01 = r0xr1[0] * r0xr1[0] + r0xr1[1] * r0xr1[1] + r0xr1[2] * r0xr1[2];
            const double n02 = r0xr2[0] * r0xr2[0] + r0xr2[1] * r0xr2[1] + r0xr2[2] * r0xr2[2];
            const double n12 = r1xr2[0] * r1xr2[0] + r1xr2[1] * r1xr2[1] + r1xr2[2] * r1xr2[2];

            double* best = r0xr1;
            double bestNorm = n01;
            if (n02 > bestNorm) { best = r0xr2; bestNorm = n02; }
            if (n12 > bestNorm) { best = r1xr2; bestNorm = n12; }

            const double norm = std::sqrt(bestNorm);
            if (norm > 1e-15)
            {
                eigVecs[0][idx] = best[0] / norm;
                eigVecs[1][idx] = best[1] / norm;
                eigVecs[2][idx] = best[2] / norm;
            }
            else
            {
                eigVecs[0][idx] = (idx == 0) ? 1.0 : 0.0;
                eigVecs[1][idx] = (idx == 1) ? 1.0 : 0.0;
                eigVecs[2][idx] = (idx == 2) ? 1.0 : 0.0;
            }
        }
    }
}

RasterizedCircleResult GeometrySolver::rasterizeCircle(const CircleModel& circle, int gridSize)
{
    RasterizedCircleResult result;
    if (!circle.valid || circle.radius <= 0.0)
    {
        return result;
    }

    // Half-grid-spacing threshold: a grid cell center is within +/- 0.5 units of the boundary.
    constexpr double kHalfCellTolerance = 0.5;

    double minDist = std::numeric_limits<double>::max();
    double maxDist = 0.0;
    GridIndex closestNode{ 0, 0 };
    double closestDelta = std::numeric_limits<double>::max();

    for (int row = 0; row < gridSize; ++row)
    {
        for (int col = 0; col < gridSize; ++col)
        {
            const double dx = static_cast<double>(col) - circle.center.x;
            const double dy = static_cast<double>(row) - circle.center.y;
            const double dist = std::hypot(dx, dy);
            const double radialError = std::fabs(dist - circle.radius);

            if (radialError < closestDelta)
            {
                closestDelta = radialError;
                closestNode = { col, row };
            }

            if (radialError <= kHalfCellTolerance)
            {
                result.highlightedPoints.push_back({ col, row });
                minDist = std::min(minDist, dist);
                maxDist = std::max(maxDist, dist);
            }
        }
    }

    // Fallback for tiny circles (R < 0.5) so at least the nearest grid point lights up
    if (result.highlightedPoints.empty())
    {
        result.highlightedPoints.push_back(closestNode);
        const double dist = std::hypot(closestNode.col - circle.center.x, closestNode.row - circle.center.y);
        minDist = dist;
        maxDist = dist;
    }

    result.innerRadius = minDist;
    result.outerRadius = maxDist;
    result.valid = true;
    return result;
}

CircleModel GeometrySolver::fitBestCircle(const std::vector<Vec2>& points)
{
    CircleModel model;
    if (points.size() < 3)
    {
        return model;
    }

    // Step 1: Center points around centroid for numerical conditioning
    Vec2 mean{ 0.0, 0.0 };
    for (const auto& p : points)
    {
        mean.x += p.x;
        mean.y += p.y;
    }
    mean.x /= static_cast<double>(points.size());
    mean.y /= static_cast<double>(points.size());

    // Step 2: Kasa algebraic least-squares fit: 2*xc*x + 2*yc*y + c = x^2 + y^2
    double ATA[3][3] = {};
    double ATb[3] = {};

    for (const auto& p : points)
    {
        const double u = p.x - mean.x;
        const double v = p.y - mean.y;
        const double rhs = u * u + v * v;
        const double row[3] = { 2.0 * u, 2.0 * v, 1.0 };

        for (int r = 0; r < 3; ++r)
        {
            ATb[r] += row[r] * rhs;
            for (int c = 0; c < 3; ++c)
            {
                ATA[r][c] += row[r] * row[c];
            }
        }
    }

    double params[3] = {};
    if (!solveLinear3x3(ATA, ATb, params))
    {
        // Points are collinear; cannot define a finite circle
        return model;
    }

    double xc = params[0];
    double yc = params[1];
    const double rSq = params[2] + xc * xc + yc * yc;
    if (rSq <= kEpsilon)
    {
        return model;
    }
    double R = std::sqrt(rSq);

    // Step 3: Gauss-Newton geometric refinement minimizing sum((dist_i - R)^2)
    for (int iter = 0; iter < 20; ++iter)
    {
        double JTJ[3][3] = {};
        double JTr[3] = {};

        for (const auto& p : points)
        {
            const double u = p.x - mean.x;
            const double v = p.y - mean.y;
            const double dist = std::hypot(u - xc, v - yc);
            if (dist < kEpsilon)
            {
                continue;
            }
            const double residual = dist - R;
            const double J[3] = { -(u - xc) / dist, -(v - yc) / dist, -1.0 };

            for (int r = 0; r < 3; ++r)
            {
                JTr[r] += J[r] * residual;
                for (int c = 0; c < 3; ++c)
                {
                    JTJ[r][c] += J[r] * J[c];
                }
            }
        }

        // Light Levenberg damping on diagonal for guaranteed stability
        for (int d = 0; d < 3; ++d)
        {
            JTJ[d][d] += 1e-9;
        }

        double delta[3] = {};
        double negJTr[3] = { -JTr[0], -JTr[1], -JTr[2] };
        if (!solveLinear3x3(JTJ, negJTr, delta))
        {
            break;
        }

        xc += delta[0];
        yc += delta[1];
        R += delta[2];

        if (std::hypot(delta[0], delta[1]) < 1e-9 && std::fabs(delta[2]) < 1e-9)
        {
            break;
        }
    }

    if (R <= kEpsilon || !std::isfinite(R))
    {
        return model;
    }

    model.center = { xc + mean.x, yc + mean.y };
    model.radius = R;
    model.valid = true;
    return model;
}

EllipseModel GeometrySolver::fitBestEllipse(const std::vector<Vec2>& points)
{
    EllipseModel result;
    // General conic has 5 degrees of freedom; require at least 5 non-degenerate points
    if (points.size() < 5)
    {
        return result;
    }

    // 1. Normalize data for numerical conditioning
    Vec2 mean{ 0.0, 0.0 };
    for (const auto& p : points)
    {
        mean.x += p.x;
        mean.y += p.y;
    }
    mean.x /= static_cast<double>(points.size());
    mean.y /= static_cast<double>(points.size());

    double maxSpan = 0.0;
    for (const auto& p : points)
    {
        maxSpan = std::max(maxSpan, std::fabs(p.x - mean.x));
        maxSpan = std::max(maxSpan, std::fabs(p.y - mean.y));
    }
    if (maxSpan < kEpsilon)
    {
        return result;
    }
    const double scale = 1.0 / maxSpan;

    // 2. Build 6x6 Scatter Matrix S = D^T * D partitioned into 3x3 blocks
    double S1[3][3] = {}; // Quadratic-Quadratic: [x^2, xy, y^2]
    double S2[3][3] = {}; // Quadratic-Linear
    double S3[3][3] = {}; // Linear-Linear:       [x, y, 1]

    for (const auto& p : points)
    {
        const double x = (p.x - mean.x) * scale;
        const double y = (p.y - mean.y) * scale;
        const double d1[3] = { x * x, x * y, y * y };
        const double d2[3] = { x, y, 1.0 };

        for (int r = 0; r < 3; ++r)
        {
            for (int c = 0; c < 3; ++c)
            {
                S1[r][c] += d1[r] * d1[c];
                S2[r][c] += d1[r] * d2[c];
                S3[r][c] += d2[r] * d2[c];
            }
        }
    }

    double invS3[3][3];
    if (!invert3x3(S3, invS3))
    {
        return result;
    }

    // Compute T = -inv(S3) * S2^T
    double T[3][3] = {};
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            for (int k = 0; k < 3; ++k)
                T[r][c] -= invS3[r][k] * S2[c][k];

    // Reduced scatter matrix M0 = S1 + S2 * T
    double M0[3][3] = {};
    for (int r = 0; r < 3; ++r)
    {
        for (int c = 0; c < 3; ++c)
        {
            M0[r][c] = S1[r][c];
            for (int k = 0; k < 3; ++k)
            {
                M0[r][c] += S2[r][k] * T[k][c];
            }
        }
    }

    // Apply inverse constraint matrix C1^-1 for 4*a*c - b^2 = 1:
    // C1 = [[0, 0, 2], [0, -1, 0], [2, 0, 0]] => C1^-1 = [[0, 0, 0.5], [0, -1, 0], [0.5, 0, 0]]
    double M[3][3] = {
        { 0.5 * M0[2][0], 0.5 * M0[2][1], 0.5 * M0[2][2] },
        {      -M0[1][0],      -M0[1][1],      -M0[1][2] },
        { 0.5 * M0[0][0], 0.5 * M0[0][1], 0.5 * M0[0][2] }
    };

    double eigVals[3] = {};
    double eigVecs[3][3] = {};
    eigen3x3General(M, eigVals, eigVecs);

    // 3. Select eigenvector satisfying the ellipse discriminant condition 4*a*c - b^2 > 0
    int bestCol = -1;
    for (int c = 0; c < 3; ++c)
    {
        const double a = eigVecs[0][c];
        const double b = eigVecs[1][c];
        const double cc = eigVecs[2][c];
        const double cond = 4.0 * a * cc - b * b;
        if (cond > 1e-10)
        {
            bestCol = c;
            break;
        }
    }

    if (bestCol < 0)
    {
        return result;
    }

    const double a1[3] = { eigVecs[0][bestCol], eigVecs[1][bestCol], eigVecs[2][bestCol] };
    double a2[3] = {};
    for (int r = 0; r < 3; ++r)
        for (int k = 0; k < 3; ++k)
            a2[r] += T[r][k] * a1[k];

    // Normalized conic coefficients: A*x^2 + B*x*y + C*y^2 + D*x + E*y + F = 0
    double A = a1[0];
    double B = a1[1];
    double C = a1[2];
    double D = a2[0];
    double E = a2[1];
    double F = a2[2];

    // Ensure A > 0
    if (A < 0.0)
    {
        A = -A; B = -B; C = -C; D = -D; E = -E; F = -F;
    }

    // 4. Convert algebraic conic parameters to geometric center, axes, and orientation
    const double denom = B * B - 4.0 * A * C;
    if (denom >= -kEpsilon)
    {
        return result;
    }

    const double normCx = (2.0 * C * D - B * E) / denom;
    const double normCy = (2.0 * A * E - B * D) / denom;

    const double numerator = 2.0 * (A * E * E + C * D * D - B * D * E + denom * F);
    const double term = std::hypot(A - C, B);

    const double rxSq = numerator / (denom * (term - (A + C)));
    const double rySq = numerator / (denom * (-term - (A + C)));

    if (rxSq <= kEpsilon || rySq <= kEpsilon)
    {
        return result;
    }

    const double rx = std::sqrt(rxSq) / scale;
    const double ry = std::sqrt(rySq) / scale;

    double theta = 0.0;
    if (std::fabs(B) > kEpsilon)
    {
        theta = 0.5 * std::atan2(B, A - C);
    }
    else if (A > C)
    {
        theta = 0.5 * std::acos(-1.0);
    }

    result.center = { normCx / scale + mean.x, normCy / scale + mean.y };
    result.semiMajor = rx;
    result.semiMinor = ry;
    result.angleRad = theta;
    result.valid = true;
    return result;
}