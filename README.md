# RasterLab
Computer Graphics Practical · C++17 · Code::Blocks · FreeGLUT

This starter provides a single window, renderer and menu. Three teal points confirm drawing works. Right-click for the menu or use 1–9, C to clear and Esc to exit. Pending tasks report their status in the title and console.

## First build on Windows
1. Accept the private repository invitation. Install Code::Blocks with MinGW GCC and Git.
2. Clone and create a branch, replacing the example task number and name with yours.

```sh
git clone https://github.com/agapemiteu/computer-graphics-project.git
cd computer-graphics-project
git switch -c task/04-octants
```

3. Use a MinGW FreeGLUT distribution matching your compiler architecture. In Code::Blocks under Settings → Compiler → Search directories, add the folder containing GL/freeglut.h to Compiler and the folder containing libfreeglut.a to Linker. Put the matching freeglut.dll on PATH or beside bin/RasterLab.exe. Keep local paths out of Git.
4. Open RasterLab.cbp and press F9. If the window fails to start, check DLL bitness and the selected GNU GCC compiler.

## Task map
Each issue corresponds to a task. Claim one with a comment. Start with 01, 02 and 04 so others can integrate early.

| Task | Source | Uses |
|---|---|---|
| 1 · DDA | [task01.cpp](src/task01.cpp) | Independent |
| 2 · First-octant Bresenham | [task02.cpp](src/task02.cpp) | Independent |
| 3 · Compare algorithms | [task03.cpp](src/task03.cpp) | 01, 02 |
| 4 · Eight octants | [task04.cpp](src/task04.cpp) | Shares decision convention with 02 |
| 5 · Closed shapes | [task05.cpp](src/task05.cpp) | 01, 04 |
| 6 · DDA validation | [task06.cpp](src/task06.cpp) | 01 |
| 7 · Diagonal cross | [task07.cpp](src/task07.cpp) | 04 |
| 8 · Regular hexagon | [task08.cpp](src/task08.cpp) | 01, 04, 05 |
| 9 · Line styles | [task09.cpp](src/task09.cpp) | 05 perimeter with 01 and 04 |
| 10 · Menu and integration | [task10.cpp](src/task10.cpp) | All demos and main.cpp |

## Working together
Read [the shared header](include/raster.hpp) first. Replace the pending implementation in your file. Keep one main and one GLUT loop. Each task returns a Scene of coloured layers. For example a demo can return `return { {dda({20,10},{30,18}), 0.f,1.f,1.f} };` once task 1 lands. Use fixed sample pixels in local tests while waiting for dependencies. Agree on header changes before merging.

- Generators return ordered integer pixels including both endpoints, with a single pixel for coincident endpoints where supported. Keep optional calculation traces separate from timed runs. Use integer arithmetic for Bresenham and take the diagonal on a zero decision.
- The default view spans −20 through 220 on each axis, with y up. Task 10 should extend the view for larger inputs. Only renderer.cpp plots pixels via GL_POINTS.
- Each member supplies tests, screenshots, calculations and explanations for their task. Use docs/taskNN/ for evidence. Follow the assignment PDF for prescribed inputs.
- Stage your own files, commit and push. Open a pull request into main, link the corresponding issue with “Closes #number” and request a teammate review. Pull main before starting the next branch.

```sh
git add src/task04.cpp
git commit -m "Implement all eight octants"
git push -u origin HEAD
```

## Linux checks
With GCC, FreeGLUT development headers and OpenGL installed, run

```sh
g++ -std=c++17 -Wall -Wextra -Iinclude tests/menu.cpp src/task*.cpp -o /tmp/checks && /tmp/checks
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -lglut -lGL -o /tmp/rasterlab
/tmp/rasterlab
```

The menu test checks registration only. The graphics smoke test creates a window and checks for OpenGL errors. Add algorithm assertions as implementations land.
