#include "RasterizerCanvas.h"
#include "BestFitCanvas.h"
#include <cstring>
#include <iostream>

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    // Default to Problem 1 unless "2" or "--fit" is passed via CLI
    bool runProblem2 = false;
    if (argc > 1 && (std::strcmp(argv[1], "2") == 0 || std::strcmp(argv[1], "--fit") == 0))
    {
        runProblem2 = true;
    }

    if (!runProblem2)
    {
        std::cout << "=== Problem 1: Circle Rasterizer ===\n"
                  << "  * Left-click and drag to define center and radius\n"
                  << "  * Release mouse button to rasterize & view inner/outer bounds\n"
                  << "  * Press 'C' to reset, 'ESC' to exit\n";
        RasterizerCanvas* canvas = new RasterizerCanvas();
        canvas->create(520, 520, "Problem 1 - Circle Rasterizer");
    }
    else
    {
        std::cout << "=== Problem 2 & Extra Credit: Best-Fit Circle & Ellipse ===\n"
                  << "  * Left-click grid points to toggle Blue / Gray\n"
                  << "  * Press 'G' to generate Best-Fit Circle (Blue)\n"
                  << "  * Press 'E' to generate Best-Fit Ellipse (Green)\n"
                  << "  * Press 'C' to clear grid, 'ESC' to exit\n";
        BestFitCanvas* canvas = new BestFitCanvas();
        canvas->create(520, 520, "Problem 2 - Best-Fit Circle & Ellipse");
    }

    glutMainLoop();
    return 0;
}