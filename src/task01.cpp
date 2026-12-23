#include "raster.hpp"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <utility>

namespace raster {
namespace {
struct DDAParameters {
    int dx, dy, steps;
    long double xi, yi;
};
DDAParameters parameters(Point a, Point b) {
    int dx = b.x-a.x, dy = b.y-a.y;
    int steps = std::max(std::abs(dx), std::abs(dy));
    return {dx, dy, steps, steps ? static_cast<long double>(dx)/steps : 0,
            steps ? static_cast<long double>(dy)/steps : 0};
}
int roundPixel(long double value) {
    // Correct tiny accumulation errors at exact half-pixel positions.
    // Periodic re-anchoring keeps errors well below this tolerance.
    return static_cast<int>(std::round(value + std::copysign(1e-10L, value)));
}
// DDA's successive fractional increments, with periodic re-anchoring
// to prevent accumulated floating-point drift on unusually long lines.
template<class Visitor>
void walk(Point a, DDAParameters p, Visitor visit) {
    long double x=a.x, y=a.y;
    for(int i=0;i<=p.steps;++i) {
        visit(i,x,y);
        x+=p.xi; y+=p.yi;
        if((i+1)%32==0) {
            x=a.x+(i+1)*p.xi;
            y=a.y+(i+1)*p.yi;
        }
    }
}
void printTrace(Point a, Point b, const Pixels& pixels) {
    auto p = parameters(a,b);
    std::cout << "\nDDA (" << a.x << ',' << a.y << ") -> (" << b.x << ',' << b.y << ")\n"
              << "dx=" << p.dx << ", dy=" << p.dy << ", steps=" << p.steps
              << ", x increment=" << p.xi << ", y increment=" << p.yi << '\n'
              << "Step\tCalculated x\tCalculated y\tPixel x\tPixel y\n";
    walk(a,p,[&](int i,long double x,long double y) {
        std::cout << i << '\t' << std::fixed << std::setprecision(3)
                  << x << '\t' << y << '\t' << pixels[i].x << '\t' << pixels[i].y << '\n';
    });
    std::cout << std::defaultfloat << std::setprecision(6);
}
}
Pixels dda(Point a, Point b) {
    auto p = parameters(a,b);
    Pixels pixels;
    pixels.reserve(static_cast<std::size_t>(p.steps)+1);
    walk(a,p,[&](int,long double x,long double y) {
        pixels.push_back({roundPixel(x), roundPixel(y)});
    });
    pixels.front()=a; pixels.back()=b;
    return pixels;
}
Scene ddaLine(Point a, Point b) {
    auto pixels=dda(a,b);
    printTrace(a,b,pixels);
    return {{pixels,.2f,.9f,.8f}};
}
Scene task1() {
    const Point a{20,20}, b{90,55}, c{20,110}, d{90,75};
    const Point e{20,150}, f{90,150}, g{140,20}, h{140,90}, single{180,150};
    Scene scene;
    const float colors[][3]={{.2f,.9f,.8f},{1,.66f,.22f},{.8f,.55f,1},{1,.4f,.55f},{1,1,1}};
    int i=0;
    for (const auto& ends : {std::pair<Point,Point>{a,b},{c,d},{e,f},{g,h},{single,single}}) {
        auto pixels=dda(ends.first,ends.second);
        printTrace(ends.first,ends.second,pixels);
        scene.push_back({pixels,colors[i][0],colors[i][1],colors[i][2]});
        ++i;
    }
    return scene;
}
}
