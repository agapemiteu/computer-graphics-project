#include "raster.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <set>
#include <utility>

namespace raster {
Scene hexagon(View view) {
    const double pi=std::acos(-1.0);
    Pixels vertices;
    std::cout << "\nRegular hexagon: x=100+50*cos(theta), y=100+50*sin(theta)\n"
              << "Vertex\tAngle\tExact x\tExact y\tRounded coordinates\n";
    for(int i=0;i<6;++i) {
        double theta=i*pi/3;
        double x=100+50*std::cos(theta), y=100+50*std::sin(theta);
        Point p{static_cast<int>(std::round(x)),static_cast<int>(std::round(y))};
        vertices.push_back(p);
        std::cout << i+1 << '\t' << i*60 << '\t' << std::fixed << std::setprecision(4)
                  << x << '\t' << y << "\t(" << p.x << ',' << p.y << ")\n";
    }
    std::cout << "Theoretical side length: 50\n";
    for(int i=0;i<6;++i) {
        auto a=vertices[i], b=vertices[(i+1)%6];
        std::cout << "Side " << i+1 << ": " << std::hypot(b.x-a.x,b.y-a.y) << '\n';
    }
    std::cout << std::defaultfloat << std::setprecision(6);
    auto d=perimeter(vertices,Algorithm::DDA), b=perimeter(vertices,Algorithm::Bresenham);
    std::set<std::pair<int,int>> ds,bs;
    for(auto p:d) ds.emplace(p.x,p.y);
    for(auto p:b) bs.emplace(p.x,p.y);
    Pixels common,onlyD,onlyB;
    for(auto p:d) (bs.count({p.x,p.y})?common:onlyD).push_back(p);
    for(auto p:b) if(!ds.count({p.x,p.y})) onlyB.push_back(p);
    std::cout << "DDA: " << d.size() << ", Bresenham: " << b.size() << ", shared: "
              << common.size() << ", differing: " << onlyD.size()+onlyB.size() << '\n';
    if(view==View::DDA) return {{d,.2f,.9f,.8f}};
    if(view==View::Bresenham) return {{b,1,.65f,.2f}};
    return {{onlyD,.2f,.9f,.8f},{onlyB,1,.65f,.2f},{common,1,1,1}};
}
Scene task8() { return hexagon(View::Both); }
}
