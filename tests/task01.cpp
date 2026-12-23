#include "raster.hpp"
#include <cassert>
#include <iostream>

using raster::Point;
using raster::Pixels;

void check(Point a, Point b, const Pixels& expected) {
    const Pixels actual = raster::dda(a, b);
    assert(actual == expected);
    assert(actual.front() == a && actual.back() == b);
}

int main() {
    check({10, 10}, {14, 12},
          {{10,10},{11,11},{12,11},{13,12},{14,12}});
    check({10, 12}, {14, 10},
          {{10,12},{11,12},{12,11},{13,11},{14,10}});
    check({2, 7}, {5, 7},
          {{2,7},{3,7},{4,7},{5,7}});
    check({4, 2}, {4, 5},
          {{4,2},{4,3},{4,4},{4,5}});
    check({4, 5}, {4, 2},
          {{4,5},{4,4},{4,3},{4,2}});
    check({3, 9}, {3, 9}, {{3,9}});
    check({5, 5}, {3, 1},
          {{5,5},{5,4},{4,3},{4,2},{3,1}});
    std::cout << "Task 1 DDA pixel tests passed.\n";
}
