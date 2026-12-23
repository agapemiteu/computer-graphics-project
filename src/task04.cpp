#include "raster.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace raster {
namespace {
const std::pair<Point,Point> cases[]={
    {{50,50},{90,70}},{{50,50},{70,90}},{{50,50},{30,90}},{{50,50},{10,70}},
    {{50,50},{10,30}},{{50,50},{30,10}},{{50,50},{70,10}},{{50,50},{90,30}},
    {{10,50},{90,50}},{{50,10},{50,90}},{{10,10},{90,90}},{{10,90},{90,10}},
    {{90,70},{50,50}},{{50,50},{50,50}}
};
Pixels generate(Point a, Point b, std::ostream* trace) {
    int dx=std::abs(b.x-a.x), dy=std::abs(b.y-a.y);
    int sx=(b.x>a.x)-(b.x<a.x), sy=(b.y>a.y)-(b.y<a.y);
    bool xMajor=dx>=dy;
    int major=std::max(dx,dy), minor=std::min(dx,dy);
    int p=2*minor-major;
    Point current=a;
    Pixels pixels{current};
    if(trace) *trace << "\nGeneral Bresenham (" << a.x << ',' << a.y << ") -> ("
        << b.x << ',' << b.y << ")\ndx=" << dx << ", dy=" << dy << ", sx=" << sx
        << ", sy=" << sy << ", dominant=" << (xMajor?"x":"y") << ", initial p=" << p
        << "\nStep\tp before\tSelected pixel\tp after\n0\t-\t(" << a.x << ',' << a.y << ")\t" << p << '\n';
    for(int i=1;i<=major;++i) {
        const int before=p;
        if(xMajor) current.x+=sx; else current.y+=sy;
        if(p>=0) {
            if(xMajor) current.y+=sy; else current.x+=sx;
            p+=2*(minor-major);
        } else p+=2*minor;
        pixels.push_back(current);
        if(trace) *trace << i << '\t' << before << "\t(" << current.x << ',' << current.y << ")\t" << p << '\n';
    }
    return pixels;
}
}
Pixels bresenhamGeneral(Point a, Point b) { return generate(a,b,nullptr); }
Scene generalLine(Point a, Point b) { return {{generate(a,b,&std::cout),.2f,.9f,.8f}}; }
Scene octantExample(int number) {
    if(number<1 || number>14) throw std::out_of_range("Choose case 1-14.");
    const auto& ab=cases[number-1];
    return generalLine(ab.first,ab.second);
}
Scene task4() {
    Scene scene;
    const float colors[][3]={{.2f,.9f,.8f},{1,.65f,.2f},{.8f,.55f,1},{1,.4f,.55f},
                            {.4f,.7f,1},{.9f,.9f,.3f},{.4f,1,.45f},{1,.5f,.8f}};
    for(int i=0;i<14;++i) {
        auto ab=cases[i];
        auto px=bresenhamGeneral(ab.first,ab.second);
        std::cout << "Case " << i+1 << ": " << px.size() << " pixels; endpoints "
                  << (px.front()==ab.first && px.back()==ab.second?"PASS":"FAIL") << '\n';
        if(i<8) scene.push_back({px,colors[i][0],colors[i][1],colors[i][2]});
    }
    return scene;
}
}
