#pragma once
#include <vector>

namespace raster {
struct Point { int x, y; };
inline bool operator==(Point a, Point b) { return a.x == b.x && a.y == b.y; }
using Pixels = std::vector<Point>;
enum class Algorithm { DDA, Bresenham };
enum class Style { Solid, Dashed, Dotted };
struct Layer {
    Pixels pixels;
    float r, g, b;
};
using Scene = std::vector<Layer>;

// Generators must never print, read input or call OpenGL.
Pixels dda(Point start, Point end);
Pixels bresenhamFirstOctant(Point start, Point end);
Pixels bresenhamGeneral(Point start, Point end);
Pixels perimeter(const Pixels& vertices, Algorithm algorithm);
Pixels styled(const Pixels& path, Style style, int dash = 5, int gap = 3);

Scene task1();
Scene task2();
Scene task3();
Scene task4();
Scene task5();
Scene task6();
Scene task7();
Scene task8();
Scene task9();
struct Entry { const char* title; Scene (*run)(); };
const std::vector<Entry>& menu();
void render(const Scene& scene);
}
