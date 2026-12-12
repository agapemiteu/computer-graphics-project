# Computer Graphics Practical Project

DDA and Bresenham’s line-drawing algorithms • C++17 • Code::Blocks • OpenGL / FreeGLUT

This is a starter. Find your file below and use the assignment PDF for the full requirements. Three points on launch check that drawing works. Use keys 1–9 to try a task, C to clear and Esc to exit. Unfinished demos report “pending”.

## First build on Windows
1. Accept the private repository invitation. Install Code::Blocks with MinGW GCC and Git.
2. Clone and create a branch, replacing the example task number and name with yours.

```sh
git clone https://github.com/agapemiteu/computer-graphics-project.git
cd computer-graphics-project
git switch -c task/04-octants
```

3. Use a MinGW FreeGLUT distribution matching your compiler architecture. In Code::Blocks under Settings → Compiler → Search directories, add the folder containing GL/freeglut.h to Compiler and the folder containing libfreeglut.a to Linker. Put the matching freeglut.dll on PATH or beside bin/ComputerGraphics.exe. Keep local paths out of Git.
4. Open ComputerGraphics.cbp and press F9. If the window fails to start, check DLL bitness and the selected GNU GCC compiler.

## Task map
See the [task issues](https://github.com/agapemiteu/computer-graphics-project/issues) for checklists. You can start with sample pixels while waiting for another member’s function.

| Task | Source | Uses |
|---|---|---|
| 1 · DDA | [task01.cpp](src/task01.cpp) | Independent |
| 2 · First-octant Bresenham | [task02.cpp](src/task02.cpp) | Independent |
| 3 · Compare algorithms | [task03.cpp](src/task03.cpp) | 01, 02 |
| 4 · Eight octants | [task04.cpp](src/task04.cpp) | Independent extension of 02 |
| 5 · Closed shapes | [task05.cpp](src/task05.cpp) | 01, 04 |
| 6 · DDA validation | [task06.cpp](src/task06.cpp) | 01 |
| 7 · Diagonal cross | [task07.cpp](src/task07.cpp) | 04 |
| 8 · Regular hexagon | [task08.cpp](src/task08.cpp) | 01, 04 (05 optional) |
| 9 · Line styles | [task09.cpp](src/task09.cpp) | 05 perimeter with 01 and 04 |
| 10 · Menu and integration | [task10.cpp](src/task10.cpp) | All demos and main.cpp |

## What we share

- Use [raster.hpp](include/raster.hpp) for Point, Pixels and the functions other tasks call. Coordinate changes with anyone using those functions. Each line returns pixels in order, including both ends. Keep input, printing and drawing outside the timed generators.
- Use one main, one window and GL_POINTS. The starter draws layers of coloured pixels with positive y upward. Task 5 passes an ordered perimeter to Task 9 with each corner included once.

## What you decide

Choose your own helpers, input flow, calculations, colours and presentation within the brief. Task 3 can use an overlap view or equally scaled side-by-side views. Task 10 owns the final menu, navigation and integration. The keyboard shortcuts and default view in main.cpp are temporary and can be replaced. The starter does not implement the assessed menu.

## Submit a task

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
g++ -std=c++17 -Wall -Wextra -Iinclude tests/link.cpp src/task*.cpp -o /tmp/checks && /tmp/checks
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -lglut -lGL -o /tmp/graphics
/tmp/graphics
```

The first check links the task modules without OpenGL. The graphics smoke test creates a window and checks for OpenGL errors. Add algorithm assertions as implementations land.
