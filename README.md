# C++ Computational Geometry & Grid Rasterization Assignment

This repository contains my original C++ implementation for the Software Engineer C++ Assignment using OpenGL/GLUT and the C++ Standard Library, with zero external third-party math or linear-algebra libraries.

## Project Structure

```text
CircleEllipseAssignment/
├── .vscode/
│   └── tasks.json              # VS Code build task (MSVC x86)
├── include/
│   ├── Canvas.h                # Base window, OpenGL drawing & event interface
│   ├── GridSpace.h             # Logical [0, 19]^2 grid <-> window pixel mapping
│   ├── GeometrySolver.h        # Rasterization, circle-fit & ellipse-fit solvers
│   ├── RasterizerCanvas.h      # Problem 1 interactive circle rasterizer
│   └── BestFitCanvas.h         # Problem 2 & Extra Credit best-fit curve canvas
├── src/
│   ├── Canvas.cpp
│   ├── GridSpace.cpp
│   ├── GeometrySolver.cpp
│   ├── RasterizerCanvas.cpp
│   ├── BestFitCanvas.cpp
│   └── main.cpp
├── lib/
│   └── glut32.lib              # 32-bit GLUT import library
├── glut32.dll                  # 32-bit GLUT runtime DLL (placed next to .exe)
└── README.md
