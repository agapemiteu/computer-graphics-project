#include "raster.hpp"
#include <iostream>
#include <stdexcept>

namespace raster {
Pixels perimeter(const Pixels& vertices, Algorithm algorithm) {
    if(vertices.size()<3) throw std::invalid_argument("At least three vertices required.");
    Pixels path;
    for(std::size_t i=0;i<vertices.size();++i) {
        auto a=vertices[i], b=vertices[(i+1)%vertices.size()];
        if(a==b) throw std::invalid_argument("Adjacent vertices must be distinct.");
        auto edge=algorithm==Algorithm::DDA?dda(a,b):bresenhamGeneral(a,b);
        // Skip the last pixel: the next edge starts at this shared corner.
        path.insert(path.end(),edge.begin(),edge.end()-1);
    }
    return path;
}
Scene shape(const Pixels& vertices, Algorithm algorithm) {
    auto path=perimeter(vertices,algorithm);
    std::cout << (algorithm==Algorithm::DDA?"DDA":"Bresenham") << " polygon: "
              << vertices.size() << " vertices, " << path.size() << " perimeter pixels\n";
    if(algorithm==Algorithm::DDA) return {{path,.2f,.9f,.8f}};
    return {{path,1,.65f,.2f}};
}
Scene shapeExample(int number, Algorithm algorithm) {
    if(number==1) return shape({{50,50},{150,50},{100,130}},algorithm);
    if(number==2) return shape({{50,50},{200,50},{200,150},{50,150}},algorithm);
    if(number==3) return shape({{100,50},{150,80},{130,140},{70,140},{50,80}},algorithm);
    throw std::out_of_range("Choose triangle, rectangle or pentagon.");
}
Scene task5() {
    auto first=shapeExample(1,Algorithm::DDA);
    for(auto alg:{Algorithm::DDA,Algorithm::Bresenham})
        for(int i=1;i<=3;++i) if(!(alg==Algorithm::DDA && i==1)) shapeExample(i,alg);
    return first;
}
}
