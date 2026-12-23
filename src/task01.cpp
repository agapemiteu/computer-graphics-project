#include "raster.hpp"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <utility>

namespace raster {
namespace {
int roundPixel(double value) {
    return static_cast<int>(std::round(value));
}

void printTrace(Point start, Point end) {
    const int dx = end.x - start.x;
    const int dy = end.y - start.y;
    const int steps = std::max(std::abs(dx), std::abs(dy));
    const double xi = steps ? static_cast<double>(dx) / steps : 0.0;
    const double yi = steps ? static_cast<double>(dy) / steps : 0.0;
    std::cout << "DDA (" << start.x << ',' << start.y << ") -> ("
              << end.x << ',' << end.y << ")\n";
    std::cout << "dx=" << dx << ", dy=" << dy << ", steps=" << steps
              << ", x increment=" << xi << ", y increment=" << yi << '\n';
    std::cout << "Step\tCalculated x\tCalculated y\tPixel x\tPixel y\n";
    double x = start.x, y = start.y;
    for (int i = 0; i <= steps; ++i) {
        std::cout << i << '\t' << std::fixed << std::setprecision(3)
                  << x << '\t' << y << '\t'
                  << roundPixel(x) << '\t' << roundPixel(y) << '\n';
        x += xi;
        y += yi;
    }
    std::cout << std::defaultfloat << '\n';
}
}

Pixels dda(Point start, Point end) {
    const int dx = end.x - start.x;
    const int dy = end.y - start.y;
    const int steps = std::max(std::abs(dx), std::abs(dy));
    if (!steps) return {start};

    const double xi = static_cast<double>(dx) / steps;
    const double yi = static_cast<double>(dy) / steps;
    double x = start.x, y = start.y;
    Pixels result;
    result.reserve(static_cast<std::size_t>(steps) + 1);
    for (int i = 0; i <= steps; ++i) {
        result.push_back({roundPixel(x), roundPixel(y)});
        x += xi;
        y += yi;
    }
    result.front() = start;
    result.back() = end;
    return result;
}

Scene task1Custom() {
    Point start{}, end{};

    std::cout << "\nTASK 1: DDA LINE-DRAWING ALGORITHM\n";
    std::cout << "Enter coordinates between -20 and 220.\n";

    std::cout << "Enter starting coordinates (x1 y1): ";
    if (!(std::cin >> start.x >> start.y)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid coordinates.\n";
        return {};
    }

    std::cout << "Enter ending coordinates (x2 y2): ";
    if (!(std::cin >> end.x >> end.y)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid coordinates.\n";
        return {};
    }

    if (start.x < -20 || start.x > 220 ||
        start.y < -20 || start.y > 220 ||
        end.x < -20 || end.x > 220 ||
        end.y < -20 || end.y > 220) {
        std::cout << "Coordinates outside drawing area.\n";
        return {};
    }

    printTrace(start, end);

    return {
        {dda(start, end), .20f, .90f, .80f}
    };
}

Scene task1() {
    const Point a{20,20}, b{90,55};     // positive slope
    const Point c{20,110}, d{90,75};    // negative slope
    const Point e{20,150}, f{90,150};   // horizontal
    const Point g{140,20}, h{140,90};   // vertical
    const Point single{180,150};
    for (const auto& ends : {
            std::pair<Point,Point>{a,b}, {c,d}, {e,f}, {g,h}, {single,single}
         }) printTrace(ends.first, ends.second);
    return {
        {dda(a,b), .20f, .90f, .80f},
        {dda(c,d), 1.f, .66f, .22f},
        {dda(e,f), .80f, .55f, 1.f},
        {dda(g,h), 1.f, .40f, .55f},
        {dda(single,single), 1.f, 1.f, 1.f}
    };
}
}
