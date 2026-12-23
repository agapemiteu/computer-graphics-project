#include "raster.hpp"
#include <cassert>
#include <iostream>
#include <algorithm>
#include <cstdlib>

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
    // Independent integer-rational half-away-from-zero reference for long,
    // translated, negative and reversed lines.
    for(Point a:Pixels{{-10000,-9999},{-1250,500},{8500,-6000},{10000,10000}})
        for(Point b:Pixels{{10000,10000},{-10000,-10000},{9000,-9500},{123,456}}) {
            const auto pixels=raster::dda(a,b);
            int n=std::max(std::abs(b.x-a.x),std::abs(b.y-a.y));
            assert(pixels.size()==static_cast<std::size_t>(n)+1);
            if(n==0) { assert(pixels.front()==a); continue; }
            auto exact=[n](int from,int to,int i) {
                long long numerator=static_cast<long long>(from)*n+static_cast<long long>(to-from)*i;
                long long rounded=(2*std::llabs(numerator)+n)/(2*n);
                return static_cast<int>(numerator<0?-rounded:rounded);
            };
            for(int i=0;i<=n;++i) {
                Point expected{exact(a.x,b.x,i),exact(a.y,b.y,i)};
                assert(pixels[i]==expected);
            }
        }
    std::cout << "Task 1 DDA pixel tests passed.\n";
}
