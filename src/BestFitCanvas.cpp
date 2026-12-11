#include "BestFitCanvas.h"
#include <cstdlib>
#include <iostream>

namespace
{
    constexpr GLfloat kPointDiameter  = 10.0f;
    constexpr GLfloat kFitStrokeWidth = 2.5f;
}

BestFitCanvas::BestFitCanvas()
    : _gridSpace(0.06)
{
    clearAll();
}

void BestFitCanvas::clearAll()
{
    for (auto& row : _selected)
    {
        row.fill(false);
    }
    _fittedCircle = CircleModel{};
    _fittedEllipse = EllipseModel{};
    _showCircle = false;
    _showEllipse = false;
}

std::vector<Vec2> BestFitCanvas::collectSelectedPoints() const
{
    std::vector<Vec2> pts;
    for (int r = 0; r < GridSpace::kGridSize; ++r)
    {
        for (int c = 0; c < GridSpace::kGridSize; ++c)
        {
            if (_selected[r][c])
            {
                pts.push_back({ static_cast<double>(c), static_cast<double>(r) });
            }
        }
    }
    return pts;
}

void BestFitCanvas::display()
{
    clear();
    _gridSpace.updateViewport(_width, _height);

    // 1. Render 20x20 grid points
    for (int row = 0; row < GridSpace::kGridSize; ++row)
    {
        for (int col = 0; col < GridSpace::kGridSize; ++col)
        {
            const Vec2 px = _gridSpace.gridToPixel(col, row);
            if (_selected[row][col])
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

    // 2. Render Best-Fit Circle (Problem 2)
    if (_showCircle && _fittedCircle.valid)
    {
        const Vec2 cPx = _gridSpace.gridToPixel(_fittedCircle.center.x, _fittedCircle.center.y);
        const GLfloat rPx = static_cast<GLfloat>(_gridSpace.gridRadiusToPixel(_fittedCircle.radius));
        drawCircle(static_cast<GLfloat>(cPx.x), static_cast<GLfloat>(cPx.y),
                   rPx, kFitStrokeWidth, 0, 70, 220);
    }

    // 3. Render Best-Fit Ellipse (Extra Credit)
    if (_showEllipse && _fittedEllipse.valid)
    {
        const Vec2 cPx = _gridSpace.gridToPixel(_fittedEllipse.center.x, _fittedEllipse.center.y);
        const GLfloat rxPx = static_cast<GLfloat>(_gridSpace.gridRadiusToPixel(_fittedEllipse.semiMajor));
        const GLfloat ryPx = static_cast<GLfloat>(_gridSpace.gridRadiusToPixel(_fittedEllipse.semiMinor));
        drawEllipse(static_cast<GLfloat>(cPx.x), static_cast<GLfloat>(cPx.y),
                    rxPx, ryPx, static_cast<GLfloat>(_fittedEllipse.angleRad),
                    kFitStrokeWidth, 15, 155, 65);
    }

    swapBuffers();
}

void BestFitCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
    {
        return;
    }

    _gridSpace.updateViewport(_width, _height);
    const GridIndex hit = _gridSpace.hitTestNode(x, y);
    if (hit.isValid())
    {
        _selected[hit.row][hit.col] = !_selected[hit.row][hit.col];
        // Invalidate stale fits whenever point set changes
        _showCircle = false;
        _showEllipse = false;
        refresh();
    }
}

void BestFitCanvas::onKeyboard(unsigned char key, int /*x*/, int /*y*/)
{
    switch (key)
    {
    case 'g':
    case 'G':
    {
        const auto pts = collectSelectedPoints();
        _fittedCircle = GeometrySolver::fitBestCircle(pts);
        _showCircle = _fittedCircle.valid;
        if (!_fittedCircle.valid)
        {
            std::cout << "[Info] Select at least 3 non-collinear points to fit a circle.\n";
        }
        refresh();
        break;
    }
    case 'e':
    case 'E':
    {
        const auto pts = collectSelectedPoints();
        _fittedEllipse = GeometrySolver::fitBestEllipse(pts);
        _showEllipse = _fittedEllipse.valid;
        if (!_fittedEllipse.valid)
        {
            std::cout << "[Info] Select at least 5 non-degenerate points to fit an ellipse.\n";
        }
        refresh();
        break;
    }
    case 'c':
    case 'C':
        clearAll();
        refresh();
        break;
    case 27: // ESC
        std::exit(0);
        break;
    default:
        break;
    }
}