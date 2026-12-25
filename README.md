# Computer Graphics Practical Project

One C++17 / OpenGL / FreeGLUT application implementing the lecturer's ten tasks.

## Run on Windows

1. Install Git and Code::Blocks with MinGW. Install the matching 64-bit or 32-bit FreeGLUT package.
2. In Settings → Compiler → Search directories, add the FreeGLUT `include` directory under Compiler and its `lib` directory under Linker. The project links `freeglut` and `opengl32`.
3. Make its matching runtime DLL (`freeglut.dll` or `libfreeglut.dll`) available via PATH or beside the executable in `bin`.
4. Clone this repository, open `ComputerGraphics.cbp` in Code::Blocks, and press F9. To update an existing clone, first commit or stash your changes, then run `git switch main` and `git pull --ff-only`.

## Use the application

**Right-click inside the graphics window** for the full menu. Choose the options in each submenu. Number keys 1–9 run the demonstrations; D enters custom DDA endpoints, B enters first-octant endpoints, and G enters general Bresenham endpoints. The input field appears near the top of the graphics window. Click it and type space-separated integers, or (on Windows) press D/B/G and type into the console without switching windows; Enter submits, Backspace edits, Esc cancels an input or exits, C clears. Input coordinates range from −10,000 through 10,000; custom polygons have 3–30 vertices.

| Task | File | Demonstration and options |
|---|---|---|
| 1 | [task01.cpp](src/task01.cpp) | Five slope/point examples, custom line, full DDA table |
| 2 | [task02.cpp](src/task02.cpp) | Three prescribed first-octant lines, custom endpoints, decision tables |
| 3 | [task03.cpp](src/task03.cpp) | Three tests plus custom; DDA only, Bresenham only, overlay; counts and timing |
| 4 | [task04.cpp](src/task04.cpp) | Eight rays, all 14 cases, custom line |
| 5 | [task05.cpp](src/task05.cpp) | Triangle, rectangle, pentagon and custom vertices; either algorithm |
| 6 | [task06.cpp](src/task06.cpp) | Eleven manually validated DDA pixels |
| 7 | [task07.cpp](src/task07.cpp) | Two 41-pixel diagonals, manual comparison and 81 unique pixels |
| 8 | [task08.cpp](src/task08.cpp) | Prescribed or custom center/radius, vertices and side lengths, either or both algorithms |
| 9 | [task09.cpp](src/task09.cpp) | Prescribed or custom rectangle, solid, dashed, dotted and custom patterns; both algorithms |
| 10 | [task10.cpp](src/task10.cpp), [main.cpp](src/main.cpp) | One menu, validation, navigation, clear and exit |

For custom geometry, right-click → **8. Regular hexagon → Custom center and radius**, select a view, and enter e.g. `0 0 40` (center x, center y, radius). Radius must be a positive integer and center ± radius must fit the coordinate range. For Task 9, right-click → **9. Line styles → DDA or Bresenham → Custom rectangle coordinates**, then choose a style and enter e.g. `10 20 90 80` (opposite corners). For the custom dash/gap option, append the two pattern lengths, e.g. `10 20 90 80 5 3`. Opposite corners must differ on both axes. The default examples and fixed manual validations in Tasks 6 and 7 remain unchanged.

The console prints calculations and comparison results. The graphics window automatically fits the selected geometry at equal coordinate scale. In comparison overlays, cyan = DDA only, orange = Bresenham only, white = common.

## Tests and report

See [calculations and validation](docs/validation.md) for the manual tables, coordinate grids and expected results. The [task-by-task evidence index](docs/task-evidence.md) links each task's worked record and available actual screenshots. Task 10's final integrated-menu screenshot is still needed.

On Linux (GCC and FreeGLUT development libraries installed):

```sh
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude tests/task01.cpp src/task01.cpp -o dda_checks && ./dda_checks
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude tests/link.cpp src/task*.cpp -o checks && ./checks
g++ -std=c++17 -Wall -Wextra -Werror -Iinclude src/*.cpp -lglut -lGL -o graphics
xvfb-run -a ./graphics --smoke
```

GitHub Actions runs the tests, builds with Linux and Windows GCC, and runs a Linux graphics smoke test. Interactive Windows input still needs a local test. No built-in line or polygon drawing primitives are used; the shared renderer plots computed pixels with GL_POINTS. The generator functions do not read input, print or call OpenGL.

## Contribute

Create a branch before editing and open a pull request against main. Keep shared function names and signatures consistent. Task evidence and screenshots can be added under `docs/`. See [issues](https://github.com/agapemiteu/computer-graphics-project/issues), [pull requests](https://github.com/agapemiteu/computer-graphics-project/pulls) and [build results](https://github.com/agapemiteu/computer-graphics-project/actions).
