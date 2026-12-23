#include "raster.hpp"
#include <iostream>
#include <stdexcept>
#include <utility>

namespace raster {
namespace {
Pixels generate(Point a, Point b, std::ostream* trace) {
    const int dx=b.x-a.x, dy=b.y-a.y;
    if (!(dx>0 && dy>0 && dy<dx))
        throw std::invalid_argument("First octant requires 0 < dy < dx.");
    int p=2*dy-dx;
    Point current=a;
    Pixels pixels{current};
    if (trace) *trace << "\nBresenham first octant (" << a.x << ',' << a.y
        << ") -> (" << b.x << ',' << b.y << ")\ndx=" << dx << ", dy=" << dy
        << ", initial p=" << p << "\nStep\tp before\tSelected pixel\tp after\n"
        << "0\t-\t(" << a.x << ',' << a.y << ")\t" << p << '\n';
    for (int i=1; i<=dx; ++i) {
        int before=p;
        ++current.x;
        if (p>=0) { ++current.y; p+=2*(dy-dx); }
        else p+=2*dy;
        pixels.push_back(current);
        if (trace) *trace << i << '\t' << before << "\t(" << current.x << ','
                          << current.y << ")\t" << p << '\n';
    }
    return pixels;
}
}
Pixels bresenhamFirstOctant(Point a, Point b) { return generate(a,b,nullptr); }
Scene firstOctantLine(Point a, Point b) { return {{generate(a,b,&std::cout),1,.65f,.2f}}; }
Scene task2() {
    Scene scene;
    const float colors[][3]={{.2f,.9f,.8f},{1,.65f,.2f},{.8f,.55f,1}};
    int i=0;
    for (const auto& ab : {std::pair<Point,Point>{{10,10},{50,30}},
                           {{20,15},{60,25}},{{30,20},{70,55}}}) {
        scene.push_back({generate(ab.first,ab.second,&std::cout),
                         colors[i][0],colors[i][1],colors[i][2]});
        ++i;
    }
    return scene;
}
}
