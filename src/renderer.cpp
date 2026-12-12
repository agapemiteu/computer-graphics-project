#include "raster.hpp"
#include <GL/freeglut.h>

void raster::render(const Scene& scene) {
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);
    for (const auto& layer : scene) {
        glColor3f(layer.r, layer.g, layer.b);
        for (Point p : layer.pixels) glVertex2i(p.x, p.y);
    }
    glEnd();
    glutSwapBuffers();
}
