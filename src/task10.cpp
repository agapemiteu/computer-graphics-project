#include "raster.hpp"
#include <stdexcept>

namespace raster {
// TODO 10 • Menu and integration
// Complete the shared menu, input validation and navigation. Exercise all nine demos, clear and exit in a single window. Check GL_POINTS only.
const std::vector<Entry>& menu() {
    static const std::vector<Entry> entries = {
        {"1. DDA", task1},
        {"2. First-octant Bresenham", task2},
        {"3. Compare algorithms", task3},
        {"4. Eight octants", task4},
        {"5. Closed shapes", task5},
        {"6. DDA validation", task6},
        {"7. Diagonal cross", task7},
        {"8. Regular hexagon", task8},
        {"9. Line styles", task9},
    };
    return entries;
}
}
