# Computer Graphics Practical Project

Our group is building **one C++ application** to draw and compare lines using DDA and Bresenham’s algorithms. Each member works on their own task inside the same Code::Blocks project.

**Start here** → [Find your task](#find-your-task) · [Set up Windows](#set-up-windows) · [Work on your task](#work-on-your-task) · [Submit your work](#submit-your-work) · [Troubleshooting](#troubleshooting)

## Find your task

Click the **task name** for its GitHub checklist and the **filename** to preview your starter code. Confirm who is working on the task in the issue to avoid duplication. The lecturer’s PDF contains the full requirements and test cases.

| Task | Source | Uses |
|---|---|---|
| [1 · DDA](https://github.com/agapemiteu/computer-graphics-project/issues/1) | [task01.cpp](src/task01.cpp) | Independent |
| [2 · First-octant Bresenham](https://github.com/agapemiteu/computer-graphics-project/issues/2) | [task02.cpp](src/task02.cpp) | Independent |
| [3 · Compare algorithms](https://github.com/agapemiteu/computer-graphics-project/issues/3) | [task03.cpp](src/task03.cpp) | 01, 02 |
| [4 · Eight octants](https://github.com/agapemiteu/computer-graphics-project/issues/4) | [task04.cpp](src/task04.cpp) | Independent extension of 02 |
| [5 · Closed shapes](https://github.com/agapemiteu/computer-graphics-project/issues/5) | [task05.cpp](src/task05.cpp) | 01, 04 |
| [6 · DDA validation](https://github.com/agapemiteu/computer-graphics-project/issues/6) | [task06.cpp](src/task06.cpp) | 01 |
| [7 · Diagonal cross](https://github.com/agapemiteu/computer-graphics-project/issues/7) | [task07.cpp](src/task07.cpp) | 04 |
| [8 · Regular hexagon](https://github.com/agapemiteu/computer-graphics-project/issues/8) | [task08.cpp](src/task08.cpp) | 01, 04 (05 optional) |
| [9 · Line styles](https://github.com/agapemiteu/computer-graphics-project/issues/9) | [task09.cpp](src/task09.cpp) | 05 perimeter with 01 and 04 |
| [10 · Menu and integration](https://github.com/agapemiteu/computer-graphics-project/issues/10) | [task10.cpp](src/task10.cpp) | All demos and main.cpp |

**Example** — If you have Task 7, work in `src/task07.cpp`. Task 4 supplies the line function you’ll use. You can prepare the manual tables and test your display with sample points while waiting for it.

## Set up Windows

1. Accept the GitHub invitation. Install Git and Code::Blocks with MinGW GCC.
2. Open Git Bash in the folder where you want to keep the project. Run these commands once to download a working copy.

```sh
git clone https://github.com/agapemiteu/computer-graphics-project.git
cd computer-graphics-project
```

3. Open **ComputerGraphics.cbp** in Code::Blocks. Expand **Sources** to find your file.
4. Get FreeGLUT for MinGW matching your compiler’s 32-bit or 64-bit architecture. In **Settings → Compiler → Search directories**, add the following paths for GNU GCC.

| Setting | Folder to select |
|---|---|
| Compiler | The include folder containing `GL/freeglut.h` |
| Linker | The library folder containing `libfreeglut.a` |

5. Put the matching `freeglut.dll` in the project’s `bin` folder beside the executable. Create the folder if needed. Keep machine-specific settings out of the project file.
6. Press **F9** to build and run. Three teal points mean the starter is drawing correctly. With the graphics window focused, press **1–9** for a demo, **C** to clear or **Esc** to exit. A “pending” message means that function still needs work. Task 10 will replace these shortcuts with the final menu.

## Work on your task

**Create a branch before editing.** A branch lets you work without changing the team’s shared version on `main`. Run these commands from the project folder with any previous work committed. Replace `04-octants` with your task number and a short name.

```sh
git switch main
git pull --ff-only origin main
git switch -c task/04-octants
```

Already created your branch? Use `git switch task/04-octants` to return to it.

1. Open your file and find the `TODO`. Replace the relevant pending exceptions with your implementation. Tasks 1, 2, 4, 5 and 9 have both a reusable function and a demo. Task 10 handles integration in [task10.cpp](src/task10.cpp) and [main.cpp](src/main.cpp).
2. Check [raster.hpp](include/raster.hpp) for shared names. A `Point` holds x and y. `Pixels` is an ordered list of points. A `Scene` contains layers, each with pixels and an RGB colour.
3. To check a demo before its dependencies are ready, try this temporary return statement inside a function that returns `Scene`. It displays two red points. Replace it with your actual result before submission.

```cpp
return { { {{20, 10}, {30, 18}}, 1.f, 0.f, 0.f } };
```

4. Press **F9**, run your demo and check the prescribed cases. Create a folder such as `docs/task04/` for screenshots, calculations, test results and explanations.

### What the team needs to agree on

- Keep shared function names, inputs and return types consistent. Discuss changes with members who call your function.
- Line functions return ordered pixels including both endpoints. Keep console output, input and drawing outside timed calculations. Task 5 supplies Task 9 with a continuous perimeter that counts each corner once.
- Use one application window and the [shared renderer](src/renderer.cpp) with `GL_POINTS`. Positive y goes upward.
- Choose your own helpers, calculations, input flow and presentation within the brief. Task 3 can use an overlay or equally scaled side-by-side views.

## Submit your work

1. Check which files changed. Stage only your own work. The example assumes you created the Task 4 evidence folder.

```sh
git status
git add src/task04.cpp docs/task04/
git diff --cached --stat
git commit -m "Implement and test all eight octants"
git push -u origin HEAD
```

2. Open [Pull requests](https://github.com/agapemiteu/computer-graphics-project/pulls) → **New pull request**. Select **base** `main` and **compare** your branch. A pull request lets teammates review your changes before merging.
3. Describe what you changed, how to run it and which cases passed. Link the issue with `Closes #4` for Task 4. Use your own issue number.
4. Ask a teammate to review and check [the build results](https://github.com/agapemiteu/computer-graphics-project/actions). To make corrections, commit and push on the same branch. The pull request updates automatically.

## Troubleshooting

| What you see | What to check |
|---|---|
| Repository not found | Accept the invitation and use the GitHub account that received it. |
| `GL/freeglut.h` missing | The compiler path should point to the folder **above** GL. |
| Cannot find `-lfreeglut` | Check the linker folder and compiler architecture. |
| Missing DLL on launch | Place the matching DLL beside `bin/ComputerGraphics.exe`. |
| Another task is pending | Check its issue. If the work has merged, commit your changes, then run `git fetch origin` and `git merge origin/main` on your branch. |
| Build passes but output looks wrong | Compare the actual pixel coordinates with the PDF cases. Automated checks only test the starter controls and graphics launch. |

## Linux checks
With GCC, FreeGLUT development headers and OpenGL installed, run

```sh
g++ -std=c++17 -Wall -Wextra -Iinclude tests/link.cpp src/task*.cpp -o /tmp/checks && /tmp/checks
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -lglut -lGL -o /tmp/graphics
/tmp/graphics
```

The first check links the task modules without OpenGL. The graphics smoke test creates a window and checks for OpenGL errors. Add algorithm assertions as implementations land.
