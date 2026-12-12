#include "raster.hpp"
#include <cassert>
int main() {
    const auto& entries = raster::menu();
    assert(entries.size() == 9);
    for (auto item : entries) assert(item.title && *item.title && item.run);
    for (auto a : entries)
        for (auto b : entries)
            assert(a.title == b.title || a.run != b.run);
}
