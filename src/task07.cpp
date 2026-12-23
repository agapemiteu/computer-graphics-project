#include "raster.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
#include <utility>

namespace raster {
Scene task7() {
    auto a=generalLine({10,10},{50,50}).front().pixels;
    auto b=generalLine({50,10},{10,50}).front().pixels;
    Pixels manualA,manualB;
    for(int i=0;i<=40;++i) {
        manualA.push_back({10+i,10+i});
        manualB.push_back({50-i,10+i});
    }
    if(a!=manualA || b!=manualB) throw std::logic_error("Task 7 manual comparison failed.");
    std::set<std::pair<int,int>> unique, second;
    for(auto p:a) unique.emplace(p.x,p.y);
    for(auto p:b) second.emplace(p.x,p.y);
    Pixels shared;
    for(auto p:a) if(second.count({p.x,p.y})) shared.push_back(p);
    for(auto p:b) unique.emplace(p.x,p.y);
    if(shared!=Pixels{{30,30}} || unique.size()!=81) throw std::logic_error("Unexpected cross intersection.");
    std::cout << "Both 41-row manual tables agree. Intersection: (30,30). Unique pixels: 81.\n";
    return {{a,.2f,.9f,.8f},{b,1,.65f,.2f},{shared,1,1,1}};
}
}
