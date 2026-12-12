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

void key(unsigned char k, int, int) {
    // Temporary demo launcher. Task 10 owns the final controls.
    if (k == 27) { glutLeaveMainLoop(); return; }
    try {
        if (k == 'c' || k == 'C') scene.clear();
        else if (k >= '1' && k <= '9') scene = raster::demo(k-'0');
        else return;
        glutSetWindowTitle("Computer Graphics | 1-9 demos, C clear, Esc exit");
    } catch (const std::exception& error) {
        scene.clear();
        std::cerr << error.what() << std::endl;
        glutSetWindowTitle(error.what());
    }
    glutPostRedisplay();
}
}

int main(int argc, char** argv) {
    bool smoke = argc > 1 && std::string(argv[1]) == "--smoke";
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(723, 723);
    glutCreateWindow("Computer Graphics | 1-9 demos, C clear, Esc exit");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
    glClearColor(.035f, .075f, .13f, 1);
    glutDisplayFunc(display);
    glutReshapeFunc(resize);
    glutKeyboardFunc(key);
    // Three isolated reference pixels confirm the renderer works before tasks land.
    scene = { { {{50,100},{100,100},{150,100}}, .2f,.9f,.8f } };
    if (smoke) {
        resize(723,723);
        display();
        return glGetError() == GL_NO_ERROR ? 0 : 1;
    }
    glutMainLoop();
}
