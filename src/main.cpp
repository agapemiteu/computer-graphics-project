#include "raster.hpp"
#include <GL/freeglut.h>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <utility>

namespace {
using namespace raster;
Scene scene;
int width=900, height=760;
int pending=0;
std::string current="Choose a task: right-click the window";
std::string prompt, input, notice;
constexpr int CLEAR=90, EXIT=91, CUSTOM_DDA=101, CUSTOM_BRES=102, CUSTOM_GENERAL=104;
constexpr int COMPARE=200, OCTANT=300, SHAPE=400, HEX=500, STYLE=600;
// Compare IDs: 200+10*case+view; case 0 = custom, 1..3 = prescribed.
View viewOf(int n) { return n==0?View::DDA:n==1?View::Bresenham:View::Both; }
Algorithm algorithmOf(int n) { return n==0?Algorithm::DDA:Algorithm::Bresenham; }
const char* viewName(View v) { return v==View::DDA?"DDA":v==View::Bresenham?"Bresenham":"overlay"; }
const char* algorithmName(Algorithm a) { return a==Algorithm::DDA?"DDA":"Bresenham"; }
const char* tasks[]={"","DDA demonstration","First-octant Bresenham","Algorithm comparison",
                     "Eight octants","Closed shapes","DDA manual validation","Bresenham cross",
                     "Regular hexagon","Styled rectangle"};

void textAt(int x,int y,const std::string& s,void* font=GLUT_BITMAP_HELVETICA_12) {
    glRasterPos2i(x,y);
    for(unsigned char c:s) glutBitmapCharacter(font,c);
}
void display() {
    // Fit every scene using one equal x/y scale, preserving its pixel coordinates.
    int size=std::max(1,std::min(width-28,height-106));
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
    glViewport((width-size)/2,64+(height-106-size)/2,size,size);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrtho(cx-span/2,cx+span/2,cy-span/2,cy+span/2,-1,1);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glPointSize(std::max(1.f,static_cast<float>(size/span)));
    render(scene);

    // Text is UI only. All line and polygon pixels still come from our algorithms.
    glViewport(0,0,width,height);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrtho(0,width,0,height,-1,1);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glColor3f(.9f,.95f,1.f);
    textAt(14,height-24,current,GLUT_BITMAP_HELVETICA_18);
    glColor3f(.65f,.77f,.88f);
    textAt(14,height-42,"Right-click: all tasks and options | 1-9: demos | D: custom DDA | C: clear | Esc: exit");
    if(pending) {
        glColor3f(.95f,.8f,.35f);
        textAt(14,44,prompt);
        std::string visible=input.size()>100?"..."+input.substr(input.size()-100):input;
        textAt(14,26,"> "+visible+"  [Enter to draw; Esc cancels]");
    } else {
        textAt(14,44,"See the console for calculations and verification results.");
        if(havePoint) textAt(14,26,"Cyan: DDA / primary | Orange: Bresenham / secondary | White: overlap");
    }
    if(!notice.empty()) {
        glColor3f(1,.55f,.4f);
        textAt(14,10,notice);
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
    std::cout << "\n" << message << "\nType in the graphics window, then press Enter.\n";
}
bool coordsValid(const std::vector<int>& values) {
    for(int v:values) if(v<-20 || v>220) return false;
    return true;
}
void submit() {
    std::vector<int> vals;
    if(!parseNumbers(input,vals)) throw std::invalid_argument("Enter space-separated integers.");
    int action=pending;
    Scene next; std::string title;
    if(action>=STYLE && action<STYLE+20) {
        if(vals.size()!=2) throw std::invalid_argument("Enter dash length and gap length.");
        auto alg=algorithmOf((action-STYLE)/10);
        next=styledRectangle(alg,Style::Dashed,vals[0],vals[1]);
        title=std::string("9. Custom line style - ")+algorithmName(alg);
    } else if(action>=SHAPE && action<SHAPE+20) {
        if(vals.size()<6 || vals.size()%2 || !coordsValid(vals))
            throw std::invalid_argument("Enter 3-30 x y pairs, each coordinate -20 to 220.");
        Pixels vertices;
        for(std::size_t i=0;i<vals.size();i+=2) vertices.push_back({vals[i],vals[i+1]});
        auto alg=algorithmOf((action-SHAPE)/10);
        next=shape(vertices,alg);
        title=std::string("5. Custom closed polygon - ")+algorithmName(alg);
    } else {
        if(vals.size()!=4 || !coordsValid(vals))
            throw std::invalid_argument("Enter four integers, each -20 to 220.");
        Point a{vals[0],vals[1]}, b{vals[2],vals[3]};
        if(action==CUSTOM_DDA) { next=ddaLine(a,b); title="1. Custom DDA"; }
        else if(action==CUSTOM_BRES) { next=firstOctantLine(a,b); title="2. Custom first-octant Bresenham"; }
        else if(action==CUSTOM_GENERAL) { next=generalLine(a,b); title="4. Custom generalized Bresenham"; }
        else { auto v=viewOf(action-COMPARE); next=compareLine(a,b,v); title=std::string("3. Custom comparison - ")+viewName(v); }
    }
    pending=0;
    setScene(std::move(next),title);
}
void menu(int action) {
    pending=0; notice.clear();
    try {
        if(action==EXIT) { glutLeaveMainLoop(); return; }
        if(action==CLEAR) setScene({},"Canvas cleared");
        else if(action>=1 && action<=9) setScene(demo(action),std::to_string(action)+". "+tasks[action]);
        else if(action==CUSTOM_DDA || action==CUSTOM_BRES || action==CUSTOM_GENERAL)
            beginInput(action,action==CUSTOM_BRES?"Enter x1 y1 x2 y2 (0 < dy < dx)":"Enter x1 y1 x2 y2 (-20 to 220)");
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
        if(k==27) { pending=0; input.clear(); notice="Input cancelled."; }
        else if(k==13) {
            try { submit(); }
            catch(const std::exception& e) { notice=e.what(); std::cerr<<notice<<'\n'; }
        } else if(k==8 || k==127) { if(!input.empty()) input.pop_back(); notice.clear(); }
        else if((k>='0' && k<='9') || k==' ' || k=='-') {
            if(input.size()<400) input+=static_cast<char>(k);
            notice.clear();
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

    int shapes[2], styles[2];
    for(int i=0;i<2;++i) {
        shapes[i]=glutCreateMenu(menu);
        glutAddMenuEntry("Custom vertices",SHAPE+10*i);
        glutAddMenuEntry("Triangle",SHAPE+10*i+1);
        glutAddMenuEntry("Rectangle",SHAPE+10*i+2);
        glutAddMenuEntry("Pentagon",SHAPE+10*i+3);
        styles[i]=glutCreateMenu(menu);
        glutAddMenuEntry("Solid",STYLE+10*i);
        glutAddMenuEntry("Dashed (5 on / 3 off)",STYLE+10*i+1);
        glutAddMenuEntry("Dotted (1 on / 3 off)",STYLE+10*i+2);
        glutAddMenuEntry("Custom dash and gap",STYLE+10*i+3);
    }
    int sh=glutCreateMenu(menu);
    glutAddSubMenu("DDA",shapes[0]); glutAddSubMenu("Bresenham",shapes[1]);
    int hx=glutCreateMenu(menu);
    glutAddMenuEntry("DDA only",HEX); glutAddMenuEntry("Bresenham only",HEX+1);
    glutAddMenuEntry("Compare both",HEX+2);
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
        menu(CUSTOM_DDA); input="2 3 8 6"; key(13,0,0); display();
        if(pending || scene.size()!=1 || scene[0].pixels.size()!=7 || glGetError()!=GL_NO_ERROR) return 1;
        menu(CUSTOM_BRES); input="10 10 50 30"; key(13,0,0); display();
        if(pending || scene.empty() || scene[0].pixels.size()!=41 || glGetError()!=GL_NO_ERROR) return 1;
        menu(CUSTOM_BRES); input="2 2 2 4"; key(13,0,0);
        if(!pending || notice.empty()) return 1;
        key(27,0,0);
        menu(CLEAR); display();
        return scene.empty() && glGetError()==GL_NO_ERROR?0:1;
    }
    std::cout << "Right-click the graphics window for the complete task menu.\n"
              << "1-9: demonstrations; D: custom DDA; B: custom first-octant; G: custom general Bresenham.\n";
    glutMainLoop();
    return 0;
}
