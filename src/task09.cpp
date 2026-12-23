#include "raster.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>

namespace raster {
Pixels styled(const Pixels& path, Style style, int dash, int gap) {
    if(style==Style::Solid) return path;
    if(style==Style::Dotted) { dash=1; gap=3; }
    if(dash<1 || gap<0 || dash>1000 || gap>1000)
        throw std::invalid_argument("Dash 1-1000; gap 0-1000.");
    Pixels visible;
    const auto period=static_cast<std::size_t>(dash+gap);
    for(std::size_t i=0;i<path.size();++i)
        if(i%period<static_cast<std::size_t>(dash)) visible.push_back(path[i]);
    return visible;
}
Scene styledRectangle(Algorithm algorithm, Style style, int dash, int gap) {
    return styledRectangle(algorithm,style,{50,50},{200,150},dash,gap);
}
Scene styledRectangle(Algorithm algorithm, Style style, Point corner1, Point corner2, int dash, int gap) {
    for(Point p:{corner1,corner2})
        if(p.x < -10000 || p.x > 10000 || p.y < -10000 || p.y > 10000)
            throw std::invalid_argument("Rectangle coordinates must be -10000 to 10000.");
    const int left=std::min(corner1.x,corner2.x), right=std::max(corner1.x,corner2.x);
    const int bottom=std::min(corner1.y,corner2.y), top=std::max(corner1.y,corner2.y);
    if(left==right || bottom==top)
        throw std::invalid_argument("Rectangle must have positive width and height.");
    auto path=perimeter({{left,bottom},{right,bottom},{right,top},{left,top}},algorithm);
    auto pixels=styled(path,style,dash,gap);
    std::cout << (algorithm==Algorithm::DDA?"DDA":"Bresenham") << " rectangle "
              << "(" << left << ',' << bottom << ") to (" << right << ',' << top << "): "
              << path.size() << " perimeter pixels; " << pixels.size() << " displayed; "
              << path.size()-pixels.size() << " omitted.\n";
    if(style!=Style::Solid)
        std::cout << "On/off pattern: " << (style==Style::Dotted?1:dash) << '/' << (style==Style::Dotted?3:gap) << '\n';
    if(algorithm==Algorithm::DDA) return {{pixels,.2f,.9f,.8f}};
    return {{pixels,1,.65f,.2f}};
}
Scene task9() {
    for(auto a:{Algorithm::DDA,Algorithm::Bresenham}) {
        styledRectangle(a,Style::Solid);
        styledRectangle(a,Style::Dashed);
        styledRectangle(a,Style::Dotted);
    }
    return styledRectangle(Algorithm::DDA,Style::Dashed);
}
}
