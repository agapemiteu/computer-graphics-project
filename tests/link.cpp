#include "raster.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <utility>

using namespace raster;
void lineProperties(const Pixels& pixels,Point a,Point b) {
    assert(!pixels.empty() && pixels.front()==a && pixels.back()==b);
    assert(pixels.size()==static_cast<std::size_t>(std::max(std::abs(b.x-a.x),std::abs(b.y-a.y))+1));
    for(std::size_t i=1;i<pixels.size();++i) {
        int dx=std::abs(pixels[i].x-pixels[i-1].x),dy=std::abs(pixels[i].y-pixels[i-1].y);
        assert(dx<=1 && dy<=1 && dx+dy>0);
    }
}
int main() {
    for(int id:{0,10}) {
        bool rejected=false;
        try { demo(id); } catch(const std::out_of_range&) { rejected=true; }
        assert(rejected);
    }
    // Task 2: independent exact rational rounding for positive first-octant lines.
    for(auto ab:{std::pair<Point,Point>{{10,10},{50,30}},{{20,15},{60,25}},{{30,20},{70,55}}}) {
        Point a=ab.first,b=ab.second;
        auto p=bresenhamFirstOctant(a,b);
        lineProperties(p,a,b);
        int dx=b.x-a.x,dy=b.y-a.y;
        for(int i=0;i<=dx;++i) {
            Point expected{a.x+i,a.y+(2*i*dy+dx)/(2*dx)};
            assert(p[i]==expected);
        }
    }
    for(Point b:Pixels{{0,0},{0,4},{4,0},{4,4},{-4,1},{4,-1},{4,5}}) {
        bool rejected=false;
        try { bresenhamFirstOctant({0,0},b); } catch(const std::invalid_argument&) { rejected=true; }
        assert(rejected);
    }
    // Task 4: all 14 prescribed lines, then a sweep including steep and negative slopes.
    const Point center{50,50};
    for(Point b:Pixels{{90,70},{70,90},{30,90},{10,70},{10,30},{30,10},{70,10},{90,30}})
        lineProperties(bresenhamGeneral(center,b),center,b);
    for(auto ab:{std::pair<Point,Point>{{10,50},{90,50}},{{50,10},{50,90}},
                {{10,10},{90,90}},{{10,90},{90,10}},{{90,70},{50,50}},{{50,50},{50,50}}})
        lineProperties(bresenhamGeneral(ab.first,ab.second),ab.first,ab.second);
    for(int x=-20;x<=20;++x) for(int y=-20;y<=20;++y) {
        Point a{0,0},b{x,y};
        auto br=bresenhamGeneral(a,b), dd=dda(a,b);
        lineProperties(br,a,b); lineProperties(dd,a,b);
        // Every raster pixel stays within half a pixel along the minor axis.
        for(Point p:br) {
            if(std::abs(x)>=std::abs(y) && x!=0)
                assert(2*std::abs(p.y*x-p.x*y)<=std::abs(x));
            else if(y!=0) assert(2*std::abs(p.y*x-p.x*y)<=std::abs(y));
        }
        for(Point p:dd) {
            if(std::abs(x)>=std::abs(y) && x!=0)
                assert(2*std::abs(p.y*x-p.x*y)<=std::abs(x));
            else if(y!=0) assert(2*std::abs(p.y*x-p.x*y)<=std::abs(y));
        }
    }
    // Tasks 5 and 9: continuous ordered boundary; each corner appears once.
    Pixels rect{{50,50},{200,50},{200,150},{50,150}};
    for(auto alg:{Algorithm::DDA,Algorithm::Bresenham}) {
        auto p=perimeter(rect,alg);
        assert(p.size()==500);
        for(Point v:rect) assert(std::count(p.begin(),p.end(),v)==1);
        for(std::size_t i=0;i<p.size();++i) {
            Point a=p[i],b=p[(i+1)%p.size()];
            assert(std::abs(a.x-b.x)+std::abs(a.y-b.y)==1);
        }
        assert(styled(p,Style::Solid)==p);
        auto dash=styled(p,Style::Dashed), dot=styled(p,Style::Dotted);
        assert(dash.size()==314 && dot.size()==125);
        Pixels expected;
        for(std::size_t i=0;i<p.size();++i) if(i%8<5) expected.push_back(p[i]);
        assert(dash==expected);
        assert(styled(p,Style::Dashed,2,2).size()==250);
        assert(styled(p,Style::Dashed,1,0)==p);
        assert(perimeter({{50,50},{150,50},{100,130}},alg).size()==260);
        assert(perimeter({{100,50},{150,80},{130,140},{70,140},{50,80}},alg).size()==280);
    }
    // Tasks 6 and 7 independently specified expected coordinates.
    Pixels manual{{20,10},{21,11},{22,12},{23,12},{24,13},{25,14},
                  {26,15},{27,16},{28,16},{29,17},{30,18}};
    assert(dda({20,10},{30,18})==manual);
    std::set<std::pair<int,int>> cross;
    for(int i=0;i<=40;++i) {
        auto p=bresenhamGeneral({10,10},{50,50})[i];
        auto q=bresenhamGeneral({50,10},{10,50})[i];
        assert((p==Point{10+i,10+i})); assert((q==Point{50-i,10+i}));
        cross.emplace(p.x,p.y); cross.emplace(q.x,q.y);
    }
    assert(cross.size()==81);
    // Exercise every scene and all three comparison/hexagon views.
    std::ostringstream sink;
    auto* old=std::cout.rdbuf(sink.rdbuf());
    for(int i=1;i<=9;++i) assert(!demo(i).empty());
    for(auto view:{View::DDA,View::Bresenham,View::Both}) {
        auto sc=compareLine({10,10},{50,30},view);
        std::size_t count=0; for(const auto& l:sc) count+=l.pixels.size();
        assert(count==41);
        auto h=hexagon(view);
        std::set<std::pair<int,int>> coords;
        for(const auto& l:h) for(auto p:l.pixels) coords.emplace(p.x,p.y);
        for(Point v:Pixels{{150,100},{125,143},{75,143},{50,100},{75,57},{125,57}})
            assert(coords.count({v.x,v.y})==1);
    }
    for(int i=1;i<=14;++i) assert(!octantExample(i).empty());
    for(auto alg:{Algorithm::DDA,Algorithm::Bresenham})
        for(int i=1;i<=3;++i) assert(!shapeExample(i,alg).empty());
    // Custom hexagon uses a translated center and a new radius;
    // check against independently calculated rounded vertices.
    const Pixels customHex{{10,-5},{-10,30},{-50,30},{-70,-5},{-50,-40},{-10,-40}};
    for(auto view:{View::DDA,View::Bresenham,View::Both}) {
        auto h=hexagon(view,{-30,-5},40);
        std::set<std::pair<int,int>> coords;
        for(const auto& l:h) for(auto p:l.pixels) coords.emplace(p.x,p.y);
        for(Point v:customHex) assert(coords.count({v.x,v.y})==1);
        if(view!=View::Both) assert(coords.size()==220);
    }
    for(auto alg:{Algorithm::DDA,Algorithm::Bresenham}) {
        // Normalize reversed opposite corners, without restarting the pattern at each corner.
        const Pixels boundary=perimeter({{-10,-20},{30,-20},{30,10},{-10,10}},alg);
        assert(boundary.size()==140);
        for(auto style:{Style::Solid,Style::Dashed,Style::Dotted}) {
            auto result=styledRectangle(alg,style,{30,10},{-10,-20});
            assert(result.size()==1 && result.front().pixels==styled(boundary,style));
        }
        auto custom=styledRectangle(alg,Style::Dashed,{30,10},{-10,-20},2,2);
        assert(custom.front().pixels==styled(boundary,Style::Dashed,2,2));
    }
    auto rejects=[](auto run) {
        try { run(); } catch(const std::invalid_argument&) { return true; }
        return false;
    };
    assert(rejects([] { hexagon(View::Both,{0,0},0); }));
    assert(rejects([] { hexagon(View::Both,{0,0},-4); }));
    assert(rejects([] { hexagon(View::Both,{9999,0},2); }));
    assert(rejects([] { styledRectangle(Algorithm::DDA,Style::Solid,{0,0},{0,30}); }));
    assert(rejects([] { styledRectangle(Algorithm::DDA,Style::Solid,{0,0},{10001,30}); }));
    assert(rejects([] { styledRectangle(Algorithm::DDA,Style::Dashed,{0,0},{30,30},0,2); }));
    // The lecturer requires at least 1,000 timing runs even on custom long lines.
    sink.str(""); sink.clear();
    compareLine({0,0},{1400,700},View::Both);
    assert(sink.str().find("over 1000 runs")!=std::string::npos);
    std::cout.rdbuf(old);
    // Task 10 input accepts negative integers, rejects malformed and overflowing tokens.
    std::vector<int> nums;
    assert(parseNumbers("2 3 8 6",nums) && nums==std::vector<int>({2,3,8,6}));
    assert(parseNumbers("-20 0 220 100",nums));
    assert(!parseNumbers("2 3.0 8 6",nums));
    assert(!parseNumbers("2-3 8 6",nums));
    assert(!parseNumbers("99999999999999",nums));
    assert(!parseNumbers("",nums));
    std::cout << "All task regression checks passed.\n";
}
