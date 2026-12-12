#include "raster.hpp"
#include <GL/freeglut.h>
#include <algorithm>
#include <iostream>
#include <string>

namespace {
raster::Scene scene;
void display() { raster::render(scene); }

void resize(int w, int h) {
    int size = std::min(w, h);
    glViewport((w-size)/2, (h-size)/2, size, size);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-20.5, 220.5, -20.5, 220.5, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glPointSize(std::max(1.f, size/241.f));
}

void selectTask(int id) {
    if (id == 11) { glutLeaveMainLoop(); return; }
    try {
        if (id == 10) scene.clear();
        else scene = raster::menu().at(id-1).run();
        glutSetWindowTitle("RasterLab | Right-click for menu");
    } catch (const std::exception& error) {
        scene.clear();
        std::cerr << error.what() << std::endl;
        glutSetWindowTitle(error.what());
    }
    glutPostRedisplay();
}

void key(unsigned char k, int, int) {
    if (k >= '1' && k <= '9') selectTask(k-'0');
    if (k == 'c' || k == 'C') selectTask(10);
    if (k == 27) selectTask(11);
}
}

int main(int argc, char** argv) {
    bool smoke = argc > 1 && std::string(argv[1]) == "--smoke";
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(723, 723);
    glutCreateWindow("RasterLab | Right-click for menu");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glClearColor(.035f, .075f, .13f, 1);
    glutDisplayFunc(display);
    glutReshapeFunc(resize);
    glutKeyboardFunc(key);
    glutCreateMenu(selectTask);
    int id = 1;
    for (auto entry : raster::menu()) glutAddMenuEntry(entry.title, id++);
    glutAddMenuEntry("10. Clear (C)", 10);
    glutAddMenuEntry("11. Exit (Esc)", 11);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    // Three isolated reference pixels confirm the renderer works before tasks land.
    scene = { { {{50,100},{100,100},{150,100}}, .2f,.9f,.8f } };
    if (smoke) {
        resize(723,723);
        display();
        return glGetError() == GL_NO_ERROR ? 0 : 1;
    }
    glutMainLoop();
}
