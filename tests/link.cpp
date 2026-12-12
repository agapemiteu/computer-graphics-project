#include "raster.hpp"
#include <stdexcept>

// Reject invalid shortcuts without launching any unfinished task.
int main() {
    for (int id : {0, 10}) {
        try { raster::demo(id); return 1; }
        catch (const std::out_of_range&) {}
    }
}
