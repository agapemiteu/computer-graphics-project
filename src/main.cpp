#include "raster.hpp"
#include <GL/freeglut.h>
#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>

namespace {
raster::Scene scene;
bool enteringCoordinates = false;
std::string coordinateInput;

void updateInputTitle() {
    std::string title =
        "Enter x1 y1 x2 y2: " + coordinateInput;
    glutSetWindowTitle(title.c_str());
}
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
    if (enteringCoordinates) {
        if (k == 27) {
            enteringCoordinates = false;
            glutSetWindowTitle("Computer Graphics");
        }
        else if (k == 13) {
            std::istringstream input(coordinateInput);
            raster::Point a, b;
            std::string extra;

            if ((input >> a.x >> a.y >> b.x >> b.y)
                && !(input >> extra)
                && a.x >= -20 && a.x <= 220
                && a.y >= -20 && a.y <= 220
                && b.x >= -20 && b.x <= 220
                && b.y >= -20 && b.y <= 220) {

                auto pixels = raster::dda(a, b);
                scene = {{pixels, .2f, .9f, .8f}};

                std::cout << "\nCustom DDA pixels:\n";
                for (const auto& p : pixels)
                    std::cout << p.x << ", "
                              << p.y << '\n';

                enteringCoordinates = false;
                glutSetWindowTitle("Task 1 - Custom DDA");
                glutPostRedisplay();
            }
            else {
                coordinateInput.clear();
                glutSetWindowTitle(
                    "Invalid input. Enter 4 integers (-20 to 220)"
                );
            }
        }
        else if (k == 8) {
            if (!coordinateInput.empty())
                coordinateInput.pop_back();
            updateInputTitle();
        }
        else if ((k >= '0' && k <= '9')
                 || k == ' ' || k == '-') {
            coordinateInput += static_cast<char>(k);
            updateInputTitle();
        }
        return;
    }

    if (k == 'd' || k == 'D') {
        enteringCoordinates = true;
        coordinateInput.clear();
        updateInputTitle();
        return;
    }
    // Temporary demo launcher. Task 10 owns the final controls.
    if (k == 27) { glutLeaveMainLoop(); return; }
    try {
        if (k == 'c' || k == 'C') scene.clear();
        else if (k == '1') scene = raster::task1();
        else if (k >= '2' && k <= '9') scene = raster::demo(k-'0');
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


