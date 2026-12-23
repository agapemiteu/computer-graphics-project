#include "raster.hpp"
#include <iostream>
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
    auto path=perimeter({{50,50},{200,50},{200,150},{50,150}},algorithm);
    auto pixels=styled(path,style,dash,gap);
    std::cout << (algorithm==Algorithm::DDA?"DDA":"Bresenham") << " rectangle: "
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
