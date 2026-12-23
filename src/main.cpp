#include "raster.hpp"
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif
#include <GL/freeglut.h>
#include <algorithm>
#include <cmath>
#ifdef _WIN32
#include <conio.h>
#include <io.h>
#include <cstdio>
#endif
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <utility>

namespace {
using namespace raster;
Scene scene;
int width=680, height=520;
constexpr int coordinateLimit=10000;
int pending=0;
std::string current="Choose a task: right-click the window";
std::string prompt, input, notice;
constexpr int CLEAR=90, EXIT=91, CUSTOM_DDA=101, CUSTOM_BRES=102, CUSTOM_GENERAL=104;
constexpr int COMPARE=200, OCTANT=300, SHAPE=400, HEX=500, CUSTOM_HEX=510, STYLE=600, CUSTOM_RECT=700;
// Compare IDs: 200+10*case+view; case 0 = custom, 1..3 = prescribed.
View viewOf(int n) { return n==0?View::DDA:n==1?View::Bresenham:View::Both; }
Algorithm algorithmOf(int n) { return n==0?Algorithm::DDA:Algorithm::Bresenham; }
const char* viewName(View v) { return v==View::DDA?"DDA":v==View::Bresenham?"Bresenham":"overlay"; }
const char* algorithmName(Algorithm a) { return a==Algorithm::DDA?"DDA":"Bresenham"; }
const char* styleName(Style style) { return style==Style::Solid?"solid":style==Style::Dotted?"dotted":"dashed"; }
const char* tasks[]={"","DDA demonstration","First-octant Bresenham","Algorithm comparison",
                     "Eight octants","Closed shapes","DDA manual validation","Bresenham cross",
                     "Regular hexagon","Styled rectangle"};

void textAt(int x,int y,const std::string& s,void* font=GLUT_BITMAP_HELVETICA_12) {
    glRasterPos2i(x,y);
    for(unsigned char c:s) glutBitmapCharacter(font,c);
}
void display() {
    // Fit every scene using one equal x/y scale, preserving its pixel coordinates.
    const int top=pending?144:92;
    const int bottom=12;
    int available=std::max(1,height-top-bottom);
    int size=std::max(1,std::min(width-28,available));
    double cx=100, cy=100, span=241;
    bool havePoint=false;
    int minx=0,maxx=0,miny=0,maxy=0;
    for(const auto& layer:scene) for(Point p:layer.pixels) {
        if(!havePoint) { minx=maxx=p.x; miny=maxy=p.y; havePoint=true; }
        minx=std::min(minx,p.x); maxx=std::max(maxx,p.x);
        miny=std::min(miny,p.y); maxy=std::max(maxy,p.y);
    }
    if(havePoint) {
        cx=(minx+maxx)/2.0; cy=(miny+maxy)/2.0;
        span=std::max(24.0,std::max(maxx-minx,maxy-miny)*1.15+8);
    }
    glViewport((width-size)/2,bottom+(available-size)/2,size,size);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrtho(cx-span/2,cx+span/2,cy-span/2,cy+span/2,-1,1);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    // Round up so consecutive solid pixels touch even at fractional zoom.
    glPointSize(std::max(1.f,static_cast<float>(std::ceil(size/span))));
    render(scene);

    // Text is UI only. All line and polygon pixels still come from our algorithms.
    glViewport(0,0,width,height);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrtho(0,width,0,height,-1,1);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glColor3f(.9f,.95f,1.f);
    textAt(14,height-24,pending?"Enter custom values":current,GLUT_BITMAP_HELVETICA_18);
    glColor3f(.65f,.77f,.88f);
    if(pending) {
        textAt(14,height-43,"Click here, type the numbers, and press Enter.");
#ifdef _WIN32
        textAt(14,height-58,"You can also type in the console.");
#else
        textAt(14,height-58,"Backspace edits; Esc cancels.");
#endif
        glColor3f(.95f,.8f,.35f);
        textAt(14,height-78,prompt);
        // Keep recent characters visible in the editable field even on a small window.
        const auto cap=static_cast<std::size_t>(std::max(8,(width-40)/9));
        std::string visible=input.size()>cap?"..."+input.substr(input.size()-cap+3):input;
        glColor3f(.35f,.55f,.65f);
        // UI border only; algorithm output is still rendered exclusively with GL_POINTS.
        glPointSize(1.f);
        glBegin(GL_POINTS);
        for(int x=10;x<width-10;++x) { glVertex2i(x,height-85); glVertex2i(x,height-112); }
        for(int y=height-112;y<=height-85;++y) { glVertex2i(10,y); glVertex2i(width-11,y); }
        glEnd();
        glColor3f(1,1,1);
        textAt(17,height-104,"> "+visible+"_",GLUT_BITMAP_HELVETICA_18);
    } else {
        textAt(14,height-42,"Right-click: menu | 1-9: demos | D: DDA | B/G: Bresenham");
        textAt(14,height-58,"C: clear | Esc: exit | Console: calculations");
        if(current.find("overlay")!=std::string::npos)
            textAt(14,height-74,"Cyan: DDA only | Orange: Bresenham only | White: shared");
    }
    if(!notice.empty()) {
        glColor3f(1,.55f,.4f);
        textAt(14,height-(pending?130:76),notice);
    }
    glutSwapBuffers();
}
void resize(int w,int h) { width=std::max(1,w); height=std::max(1,h); glutPostRedisplay(); }

void setScene(Scene next,const std::string& title) {
    scene=std::move(next); current=title; notice.clear();
    glutSetWindowTitle(("Computer Graphics | "+title).c_str());
}
void beginInput(int action,const std::string& message) {
    pending=action; input.clear(); prompt=message; notice.clear();
    glutSetWindowTitle("Computer Graphics | Enter custom values");
    std::cout << "\n" << message << "\n";
#ifdef _WIN32
    std::cout << "Type here OR in the graphics window, then press Enter.\n";
#else
    std::cout << "Type in the graphics window, then press Enter.\n";
#endif
    std::cout << "> " << std::flush;
}
bool coordsValid(const std::vector<int>& values) {
    for(int v:values) if(v < -coordinateLimit || v > coordinateLimit) return false;
    return true;
}
void submit() {
    std::vector<int> vals;
    if(!parseNumbers(input,vals)) throw std::invalid_argument("Enter space-separated integers.");
    int action=pending;
    Scene next; std::string title;
    if(action>=CUSTOM_HEX && action<=CUSTOM_HEX+2) {
        if(vals.size()!=3) throw std::invalid_argument("Enter three integers: center x, center y, radius.");
        auto v=viewOf(action-CUSTOM_HEX);
        next=hexagon(v,{vals[0],vals[1]},vals[2]);
        title=std::string("8. Custom regular hexagon - ")+viewName(v);
    } else if(action>=CUSTOM_RECT && action<CUSTOM_RECT+20) {
        auto alg=algorithmOf((action-CUSTOM_RECT)/10);
        int mode=(action-CUSTOM_RECT)%10;
        if(vals.size()!=static_cast<std::size_t>(mode==3?6:4))
            throw std::invalid_argument(mode==3?"Enter x1 y1 x2 y2 dash gap.":"Enter x1 y1 x2 y2 (opposite corners).");
        auto style=mode==3?Style::Dashed:static_cast<Style>(mode);
        next=styledRectangle(alg,style,{vals[0],vals[1]},{vals[2],vals[3]},
                             mode==3?vals[4]:5,mode==3?vals[5]:3);
        title=std::string("9. Custom rectangle - ")+algorithmName(alg)+" "+styleName(style);
    } else if(action>=STYLE && action<STYLE+20) {
        if(vals.size()!=2) throw std::invalid_argument("Enter dash length and gap length.");
        auto alg=algorithmOf((action-STYLE)/10);
        next=styledRectangle(alg,Style::Dashed,vals[0],vals[1]);
        title=std::string("9. Custom line style - ")+algorithmName(alg);
    } else if(action>=SHAPE && action<SHAPE+20) {
        if(vals.size()<6 || vals.size()>60 || vals.size()%2 || !coordsValid(vals))
            throw std::invalid_argument("Enter 3-30 x y pairs, each coordinate -10000 to 10000.");
        Pixels vertices;
        for(std::size_t i=0;i<vals.size();i+=2) vertices.push_back({vals[i],vals[i+1]});
        auto alg=algorithmOf((action-SHAPE)/10);
        next=shape(vertices,alg);
        title=std::string("5. Custom closed polygon - ")+algorithmName(alg);
    } else {
        if(vals.size()!=4 || !coordsValid(vals))
            throw std::invalid_argument("Enter four integers, each -10000 to 10000.");
        Point a{vals[0],vals[1]}, b{vals[2],vals[3]};
        if(action==CUSTOM_DDA) { next=ddaLine(a,b); title="1. Custom DDA"; }
        else if(action==CUSTOM_BRES) { next=firstOctantLine(a,b); title="2. Custom first-octant Bresenham"; }
        else if(action==CUSTOM_GENERAL) { next=generalLine(a,b); title="4. Custom generalized Bresenham"; }
        else { auto v=viewOf(action-COMPARE); next=compareLine(a,b,v); title=std::string("3. Custom comparison - ")+viewName(v); }
    }
    pending=0;
    input.clear();
    setScene(std::move(next),title);
}
void menu(int action) {
    pending=0; input.clear(); notice.clear();
    glutSetWindowTitle(("Computer Graphics | "+current).c_str());
    try {
        if(action==EXIT) { glutLeaveMainLoop(); return; }
        if(action==CLEAR) setScene({},"Canvas cleared");
        else if(action>=1 && action<=9) {
            std::string title=std::to_string(action)+". "+tasks[action];
            if(action==3) title+=" - example 1 overlay";
            if(action==5) title+=" - DDA triangle";
            if(action==8) title+=" - overlay";
            if(action==9) title+=" - DDA dashed";
            setScene(demo(action),title);
        }
        else if(action==CUSTOM_DDA || action==CUSTOM_BRES || action==CUSTOM_GENERAL)
            beginInput(action,action==CUSTOM_BRES?"Enter x1 y1 x2 y2 (0 < dy < dx)":"Enter x1 y1 x2 y2 (-10000 to 10000)");
        else if(action>=COMPARE && action<COMPARE+40) {
            int example=(action-COMPARE)/10;
            auto v=viewOf((action-COMPARE)%10);
            if(!example) beginInput(action,"Enter x1 y1 x2 y2 (first octant: 0 < dy < dx)");
            else {
                const Point starts[]={{10,10},{20,15},{30,20}}, ends[]={{50,30},{60,25},{70,55}};
                setScene(compareLine(starts[example-1],ends[example-1],v),
                         "3. Comparison "+std::to_string(example)+" - "+viewName(v));
            }
        }
        else if(action>=OCTANT+1 && action<=OCTANT+14)
            setScene(octantExample(action-OCTANT),"4. Bresenham case "+std::to_string(action-OCTANT));
        else if(action>=SHAPE && action<SHAPE+20) {
            auto alg=algorithmOf((action-SHAPE)/10); int example=(action-SHAPE)%10;
            if(!example) beginInput(action,"Enter vertices as x1 y1 x2 y2 x3 y3 ... (3-30 vertices)");
            else setScene(shapeExample(example,alg),"5. Shape "+std::to_string(example)+" - "+algorithmName(alg));
        }
        else if(action>=CUSTOM_HEX && action<=CUSTOM_HEX+2)
            beginInput(action,"Enter center x, center y, radius (e.g. 100 100 50)");
        else if(action>=CUSTOM_RECT && action<CUSTOM_RECT+20) {
            int mode=(action-CUSTOM_RECT)%10;
            beginInput(action,mode==3?"Enter x1 y1 x2 y2 dash gap":"Enter x1 y1 x2 y2 (opposite corners)");
        }
        else if(action>=HEX && action<=HEX+2) {
            auto v=viewOf(action-HEX);
            setScene(hexagon(v),std::string("8. Hexagon - ")+viewName(v));
        }
        else if(action>=STYLE && action<STYLE+20) {
            auto alg=algorithmOf((action-STYLE)/10); int mode=(action-STYLE)%10;
            if(mode==3) beginInput(action,"Enter dash length (1-1000) and gap length (0-1000)");
            else setScene(styledRectangle(alg,static_cast<Style>(mode)),std::string("9. Rectangle - ")+algorithmName(alg)+(mode==0?" solid":mode==1?" dashed":" dotted"));
        }
    } catch(const std::exception& e) { notice=e.what(); std::cerr<<notice<<'\n'; }
    glutPostRedisplay();
}
void key(unsigned char k,int,int) {
    if(pending) {
        if(k==27) {
            pending=0; input.clear(); notice="Input cancelled.";
            glutSetWindowTitle(("Computer Graphics | "+current).c_str());
            std::cout << "\nInput cancelled.\n";
        }
        else if(k==13 || k==10) {
            std::cout << "\nSubmitted: " << input << '\n';
            try { submit(); }
            catch(const std::exception& e) { notice=e.what(); std::cerr<<notice<<'\n'; }
        } else if(k==8 || k==127) { if(!input.empty()) input.pop_back(); notice.clear(); }
        else if(k>=32 && k<=126) {
            // Preserve invalid characters so validation reports an error instead
            // of silently turning e.g. 3.5 into 35.
            if(input.size()<512) { input+=static_cast<char>(k); notice.clear(); }
            else notice="Input too long. Use Backspace to edit.";
        }
        glutPostRedisplay(); return;
    }
    if(k>='1' && k<='9') menu(k-'0');
    else if(k=='d' || k=='D') menu(CUSTOM_DDA);
    else if(k=='b' || k=='B') menu(CUSTOM_BRES);
    else if(k=='g' || k=='G') menu(CUSTOM_GENERAL);
    else if(k=='c' || k=='C') menu(CLEAR);
    else if(k==27) menu(EXIT);
}
#ifdef _WIN32
void pollConsole(int) {
    // No std::cin in GLUT callbacks: the window stays responsive while the
    // user edits input in either the terminal or the graphics window.
    if(_isatty(_fileno(stdin))) {
        for(int i=0;i<128 && _kbhit();++i) {
            int ch=_getch();
            if(ch==0 || ch==224) { (void)_getch(); continue; } // extended keys
            if(pending && ch>=32 && ch<=126 && input.size()<512)
                std::cout << static_cast<char>(ch) << std::flush;
            else if(pending && ch==8 && !input.empty()) std::cout << "\b \b" << std::flush;
            // Only the graphics window's Esc exits the application.
            if(!pending && ch==27) continue;
            key(static_cast<unsigned char>(ch),0,0);
            if(pending && ch==13) std::cout << "> " << input << std::flush;
        }
    }
    glutTimerFunc(30,pollConsole,0);
}
#endif
int lineMenu(int demoId,int customId) {
    int id=glutCreateMenu(menu);
    glutAddMenuEntry("Prescribed examples",demoId);
    glutAddMenuEntry("Enter coordinates",customId);
    return id;
}
void setupMenu() {
    int d=lineMenu(1,CUSTOM_DDA), b=lineMenu(2,CUSTOM_BRES);
    int comparisons[4];
    for(int i=0;i<4;++i) {
        comparisons[i]=glutCreateMenu(menu);
        glutAddMenuEntry("DDA only",COMPARE+i*10);
        glutAddMenuEntry("Bresenham only",COMPARE+i*10+1);
        glutAddMenuEntry("Both (three-colour overlay)",COMPARE+i*10+2);
    }
    int comp=glutCreateMenu(menu);
    glutAddMenuEntry("Run all three comparisons",3);
    glutAddSubMenu("Custom line",comparisons[0]);
    glutAddSubMenu("Example 1: (10,10) to (50,30)",comparisons[1]);
    glutAddSubMenu("Example 2: (20,15) to (60,25)",comparisons[2]);
    glutAddSubMenu("Example 3: (30,20) to (70,55)",comparisons[3]);

    int oct=glutCreateMenu(menu);
    glutAddMenuEntry("Eight rays / verify all 14 cases",4);
    glutAddMenuEntry("Enter coordinates",CUSTOM_GENERAL);
    for(int i=1;i<=14;++i) {
        std::string name="Case "+std::to_string(i);
        glutAddMenuEntry(name.c_str(),OCTANT+i);
    }

    int shapes[2], styles[2], customStyles[2];
    for(int i=0;i<2;++i) {
        shapes[i]=glutCreateMenu(menu);
        glutAddMenuEntry("Custom vertices",SHAPE+10*i);
        glutAddMenuEntry("Triangle",SHAPE+10*i+1);
        glutAddMenuEntry("Rectangle",SHAPE+10*i+2);
        glutAddMenuEntry("Pentagon",SHAPE+10*i+3);
        customStyles[i]=glutCreateMenu(menu);
        glutAddMenuEntry("Solid",CUSTOM_RECT+10*i);
        glutAddMenuEntry("Dashed (5 on / 3 off)",CUSTOM_RECT+10*i+1);
        glutAddMenuEntry("Dotted (1 on / 3 off)",CUSTOM_RECT+10*i+2);
        glutAddMenuEntry("Custom dash and gap",CUSTOM_RECT+10*i+3);
        styles[i]=glutCreateMenu(menu);
        glutAddMenuEntry("Solid",STYLE+10*i);
        glutAddMenuEntry("Dashed (5 on / 3 off)",STYLE+10*i+1);
        glutAddMenuEntry("Dotted (1 on / 3 off)",STYLE+10*i+2);
        glutAddMenuEntry("Custom dash and gap",STYLE+10*i+3);
        glutAddSubMenu("Custom rectangle coordinates",customStyles[i]);
    }
    int sh=glutCreateMenu(menu);
    glutAddSubMenu("DDA",shapes[0]); glutAddSubMenu("Bresenham",shapes[1]);
    int customHex=glutCreateMenu(menu);
    glutAddMenuEntry("DDA only",CUSTOM_HEX);
    glutAddMenuEntry("Bresenham only",CUSTOM_HEX+1);
    glutAddMenuEntry("Compare both",CUSTOM_HEX+2);
    int hx=glutCreateMenu(menu);
    glutAddMenuEntry("DDA only (assignment)",HEX); glutAddMenuEntry("Bresenham only (assignment)",HEX+1);
    glutAddMenuEntry("Compare both (assignment)",HEX+2);
    glutAddSubMenu("Custom center and radius",customHex);
    int st=glutCreateMenu(menu);
    glutAddSubMenu("DDA",styles[0]); glutAddSubMenu("Bresenham",styles[1]);

    glutCreateMenu(menu);
    glutAddSubMenu("1. DDA line",d);
    glutAddSubMenu("2. First-octant Bresenham",b);
    glutAddSubMenu("3. Compare algorithms",comp);
    glutAddSubMenu("4. All eight octants",oct);
    glutAddSubMenu("5. Closed shapes",sh);
    glutAddMenuEntry("6. DDA validation",6);
    glutAddMenuEntry("7. Bresenham cross",7);
    glutAddSubMenu("8. Regular hexagon",hx);
    glutAddSubMenu("9. Line styles",st);
    glutAddMenuEntry("10. Clear",CLEAR);
    glutAddMenuEntry("11. Exit",EXIT);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}
}

int main(int argc,char** argv) {
    bool smoke=argc>1 && std::string(argv[1])=="--smoke";
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    // Modest initial size and predictable position for high-DPI desktops.
    const int sw=glutGet(GLUT_SCREEN_WIDTH), sh=glutGet(GLUT_SCREEN_HEIGHT);
    if(sw>100) width=std::min(width,sw-60);
    if(sh>100) height=std::min(height,sh-100);
    glutInitWindowPosition(24,36);
    glutInitWindowSize(width,height);
    glutCreateWindow("Computer Graphics | Right-click for menu");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE,GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glClearColor(.035f,.075f,.13f,1);
    glutDisplayFunc(display); glutReshapeFunc(resize); glutKeyboardFunc(key);
    setupMenu();
    if(smoke) {
        for(int i=1;i<=9;++i) {
            menu(i); display();
            if(scene.empty() || !notice.empty() || glGetError()!=GL_NO_ERROR) return 1;
        }
        auto type=[](const std::string& values) {
            for(unsigned char ch:values) key(ch,0,0);
            key(13,0,0);
            display();
        };
        auto good=[]() { return !pending && notice.empty() && !scene.empty() && glGetError()==GL_NO_ERROR; };
        key('d',0,0);
        display(); // input prompt before any character is entered
        type("2 3 8 6");
        if(!good() || scene.size()!=1 || scene[0].pixels!=dda({2,3},{8,6})) return 1;
        key('d',0,0); type("-1250 -500 1500 400");
        if(!good() || !(scene[0].pixels.front()==Point{-1250,-500}) || !(scene[0].pixels.back()==Point{1500,400})) return 1;
        key('d',0,0); type("2 3.5 8 6");
        if(!pending || notice.empty()) return 1;
        key(27,0,0);
        key('d',0,0); type("10001 0 2 3");
        if(!pending || notice.empty()) return 1;
        key(27,0,0);
        key('b',0,0); type("2 2 2 4");
        if(!pending || notice.empty()) return 1;
        key(27,0,0);
        key('b',0,0); type("10 10 50 30");
        if(!good() || scene[0].pixels.size()!=41) return 1;
        key('g',0,0); type("10 10 -20 -40");
        if(!good() || scene[0].pixels.size()!=51) return 1;
        for(int v=0;v<3;++v) {
            menu(COMPARE+v); type("10 10 50 30"); if(!good()) return 1;
            for(int i=1;i<=3;++i) { menu(COMPARE+i*10+v); display(); if(!good()) return 1; }
            menu(HEX+v); display(); if(!good()) return 1;
            menu(CUSTOM_HEX+v); type("0 0 20"); if(!good()) return 1;
            auto expected=hexagon(viewOf(v),{0,0},20);
            if(scene.size()!=expected.size()) return 1;
            for(std::size_t j=0;j<scene.size();++j)
                if(scene[j].pixels!=expected[j].pixels) return 1;
        }
        menu(CUSTOM_HEX); type("0 0 0"); if(!pending || notice.empty()) return 1;
        key(27,0,0);
        menu(CUSTOM_HEX); type("9999 0 2"); if(!pending || notice.empty()) return 1;
        key(27,0,0);
        for(int i=1;i<=14;++i) { menu(OCTANT+i); display(); if(!good()) return 1; }
        for(int alg=0;alg<2;++alg) {
            menu(SHAPE+alg*10); type("0 0 100 0 50 80"); if(!good()) return 1;
            for(int i=1;i<=3;++i) { menu(SHAPE+alg*10+i); display(); if(!good()) return 1; }
            for(int i=0;i<=2;++i) { menu(STYLE+alg*10+i); display(); if(!good()) return 1; }
            menu(STYLE+alg*10+3); type("0 2"); if(!pending || notice.empty()) return 1;
            key(27,0,0);
            menu(STYLE+alg*10+3); type("2 2"); if(!good() || scene[0].pixels.size()!=250) return 1;
            for(int mode=0;mode<4;++mode) {
                menu(CUSTOM_RECT+alg*10+mode);
                type(mode==3?"30 10 -10 -20 2 2":"30 10 -10 -20");
                if(!good()) return 1;
                const std::size_t counts[]={140,89,35,70};
                if(scene[0].pixels.size()!=counts[mode]) return 1;
            }
            menu(CUSTOM_RECT+alg*10); type("0 0 0 30"); if(!pending || notice.empty()) return 1;
            key(27,0,0);
            menu(CUSTOM_RECT+alg*10+3); type("0 0 30 40 2 -1"); if(!pending || notice.empty()) return 1;
            key(27,0,0);
        }
        key('d',0,0); key('1',0,0); key('2',0,0); key(8,0,0); type(" 0 3 0");
        if(!good() || !(scene[0].pixels.front()==Point{1,0})) return 1;
        menu(CLEAR); display();
        return scene.empty() && glGetError()==GL_NO_ERROR?0:1;
    }
    std::cout << "Right-click the graphics window for the complete task menu.\n"
              << "1-9: demonstrations; D: custom DDA; B: custom first-octant; G: custom general Bresenham.\n";
#ifdef _WIN32
    std::cout << "These shortcuts also work in this console; type D for custom DDA.\n" << std::flush;
    glutTimerFunc(30,pollConsole,0);
#endif
    glutMainLoop();
    return 0;
}
