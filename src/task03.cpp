#include "raster.hpp"
#include <chrono>
#include <algorithm>
#include <iostream>
#include <set>
#include <utility>

namespace raster {
namespace {
using Generator=Pixels(*)(Point,Point);
double meanTime(Generator gen, Point a, Point b, int repetitions) {
    volatile std::size_t count=0; // Ensure the generated result is consumed.
    auto begin=std::chrono::steady_clock::now();
    for(int i=0;i<repetitions;++i) count+=gen(a,b).size();
    auto end=std::chrono::steady_clock::now();
    (void)count;
    return std::chrono::duration<double,std::micro>(end-begin).count()/repetitions;
}
}
Scene compareLine(Point a, Point b, View view) {
    auto d=dda(a,b), br=bresenhamFirstOctant(a,b);
    std::set<std::pair<int,int>> ds,bs;
    for(auto p:d) ds.emplace(p.x,p.y);
    for(auto p:br) bs.emplace(p.x,p.y);
    Pixels common,onlyD,onlyB;
    for(auto p:d) (bs.count({p.x,p.y})?common:onlyD).push_back(p);
    for(auto p:br) if(!ds.count({p.x,p.y})) onlyB.push_back(p);
    // Both algorithms use the same repetitions, never fewer than the
    // lecturer's required 1,000, even for long custom lines.
    const int repetitions=std::max(1000,std::min(2000,1000000/static_cast<int>(d.size())));
    if(d.size()>1000) std::cout << "\nTiming " << repetitions << " runs per algorithm; large lines may take a moment.\n" << std::flush;
    const double dt=meanTime(dda,a,b,repetitions), bt=meanTime(bresenhamFirstOctant,a,b,repetitions);
    std::cout << "\nComparison (" << a.x << ',' << a.y << ") -> (" << b.x << ',' << b.y << ")\n"
        << "DDA pixels: " << d.size() << "\nBresenham pixels: " << br.size()
        << "\nIdentical: " << common.size() << "\nDDA-only: " << onlyD.size()
        << "\nBresenham-only: " << onlyB.size()
        << "\nTotal differing (symmetric difference): " << onlyD.size()+onlyB.size()
        << "\nEndpoints correct: DDA " << (d.front()==a && d.back()==b ? "yes":"no")
        << ", Bresenham " << (br.front()==a && br.back()==b ? "yes":"no")
        << "\nMean generation time over " << repetitions << " runs (microseconds): DDA " << dt
        << ", Bresenham " << bt << '\n'
        << "Overlay: cyan DDA only, orange Bresenham only, white shared.\n";
    if(view==View::DDA) return {{d,.2f,.9f,.8f}};
    if(view==View::Bresenham) return {{br,1,.65f,.2f}};
    return {{onlyD,.2f,.9f,.8f},{onlyB,1,.65f,.2f},{common,1,1,1}};
}
Scene task3() {
    // All three comparisons run separately; display the first on the canvas.
    auto first=compareLine({10,10},{50,30},View::Both);
    compareLine({20,15},{60,25},View::Both);
    compareLine({30,20},{70,55},View::Both);
    std::cout << "Showing comparison 1; select individual examples from the menu.\n";
    return first;
}
}
