#pragma once
#include <vector>
#include <string>

namespace raster {
struct Point { int x, y; };
inline bool operator==(Point a, Point b) { return a.x == b.x && a.y == b.y; }
using Pixels = std::vector<Point>;
enum class Algorithm { DDA, Bresenham };
enum class Style { Solid, Dashed, Dotted };
enum class View { DDA, Bresenham, Both };
struct Layer { Pixels pixels; float r, g, b; };
using Scene = std::vector<Layer>;

// Pixel generators do not read input, print or call OpenGL.
Pixels dda(Point start, Point end);
Pixels bresenhamFirstOctant(Point start, Point end);
Pixels bresenhamGeneral(Point start, Point end);
Pixels perimeter(const Pixels& vertices, Algorithm algorithm);
Pixels styled(const Pixels& path, Style style, int dash = 5, int gap = 3);

Scene ddaLine(Point start, Point end);
Scene firstOctantLine(Point start, Point end);
Scene compareLine(Point start, Point end, View view);
Scene generalLine(Point start, Point end);
Scene shape(const Pixels& vertices, Algorithm algorithm);
Scene shapeExample(int number, Algorithm algorithm);
Scene octantExample(int number);
Scene hexagon(View view, Point center = {100,100}, int radius = 50);
Scene styledRectangle(Algorithm algorithm, Style style, int dash = 5, int gap = 3);
Scene styledRectangle(Algorithm algorithm, Style style, Point corner1, Point corner2, int dash = 5, int gap = 3);
Scene task1();
Scene task2();
Scene task3();
Scene task4();
Scene task5();
Scene task6();
Scene task7();
Scene task8();
Scene task9();
Scene demo(int number);
void render(const Scene& scene);

// Task 10: validate keyboard input independently of GLUT.
bool parseNumbers(const std::string& input, std::vector<int>& values);
}
