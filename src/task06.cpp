#include "raster.hpp"
#include <iostream>
#include <stdexcept>

namespace raster {
Scene task6() {
    // Manual result: x=20+i, y=10+0.8i, rounded independently.
    const Pixels expected={{20,10},{21,11},{22,12},{23,12},{24,13},{25,14},
                           {26,15},{27,16},{28,16},{29,17},{30,18}};
    auto scene=ddaLine({20,10},{30,18});
    auto& actual=scene.front().pixels;
    std::cout << "Slope = 0.8\nStep\tManual pixel\tProgram pixel\tMatch\n";
    for(std::size_t i=0;i<expected.size() && i<actual.size();++i)
        std::cout << i << "\t(" << expected[i].x << ',' << expected[i].y << ")\t("
                  << actual[i].x << ',' << actual[i].y << ")\t"
                  << (expected[i]==actual[i]?"yes":"no") << '\n';
    if(actual!=expected) throw std::logic_error("Task 6 manual comparison failed.");
    std::cout << "All 11 pixels agree. No discrepancies.\n";
    return scene;
}
}
