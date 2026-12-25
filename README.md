# Computer Graphics Practical Project

One C++17 / OpenGL / FreeGLUT application implementing the lecturer's ten tasks.

## Getting the project ready on Windows

This guide is for a first-time setup on Windows using Code::Blocks. You will need:

- Code::Blocks with the GNU GCC/MinGW compiler.
- The project files from this GitHub repository.
- FreeGLUT, which provides the window and keyboard support used by the graphics program.

### 1. Install Code::Blocks with the compiler

1. Open the [official Code::Blocks downloads page](https://www.codeblocks.org/downloads/binaries/).
2. In the Windows section, choose the **64-bit MinGW setup** named `codeblocks-25.03mingw-setup.exe`. This installer includes Code::Blocks and the GNU compiler tools. The regular installer without `mingw` may leave you with no compiler.
3. If the official page sends you to dAppCDN, use the [Code::Blocks 25.03 MinGW download page](https://dappcdn.com/download/devtools/code-blocks?get=codeblocks-25.03mingw-setup.exe). Choose the same file name there.
4. Run the downloaded installer. Keep the default components selected and finish the installation.
5. Open Code::Blocks. If it asks which compiler to use, select **GNU GCC Compiler** and confirm.

If Code::Blocks is already installed but reports **“No compiler detected”**, open **Settings → Compiler → Toolchain executables**, select **GNU GCC Compiler**, then click **Auto-detect**. The compiler installation folder should be found automatically. If it is not found, install the MinGW version from step 2, then try Auto-detect again.

### 2. Download the project

You can either download a ZIP or clone with Git. For classmates who are new to Git, the ZIP is the simpler choice.

**ZIP method**

1. Download the [project ZIP from GitHub](https://github.com/agapemiteu/computer-graphics-project/archive/refs/heads/main.zip).
2. When the download finishes, right-click the ZIP and choose **Extract All…**.
3. Pick a folder you can find again, such as `Documents\computer-graphics-project`, and extract it.
4. Open the extracted folder. You should see `ComputerGraphics.cbp`, plus the `src`, `include`, `docs`, and other project folders.

Do not try to build the project while it is still inside the ZIP. Code::Blocks needs the full extracted folder because the project file refers to source and header files beside it.

**Git method (optional)**

If Git is installed, open PowerShell in the folder where you keep projects and run:

```powershell
git clone https://github.com/agapemiteu/computer-graphics-project.git
```

This creates a `computer-graphics-project` folder containing the same files.

### 3. Install FreeGLUT

The project includes OpenGL code that uses the header `<GL/freeglut.h>`. Code::Blocks and GCC do not include FreeGLUT, so it must be installed separately.

1. Open the [official FreeGLUT website](https://freeglut.sourceforge.net/). Its download section links to Windows packages and installation options.
2. Use the Windows package that matches your compiler. For this project, Code::Blocks with the bundled MinGW compiler means you need a **MinGW FreeGLUT package**, with the same 64-bit or 32-bit architecture as Code::Blocks.
3. If you use MSYS2, install the UCRT64 package from the [MSYS2 FreeGLUT package page](https://packages.msys2.org/package/mingw-w64-ucrt-x86_64-freeglut). The package files are under the MSYS2 UCRT64 installation folder, usually `C:\msys64\ucrt64`.

Keep the FreeGLUT folder somewhere permanent. Do not delete or move it after configuring Code::Blocks.

### 4. Point Code::Blocks to FreeGLUT

If your FreeGLUT package has `include`, `lib`, and `bin` folders, add its paths in Code::Blocks:

1. Open **Settings → Compiler…** and select **GNU GCC Compiler**.
2. Open the **Search directories** tab, then the **Compiler** subtab. Click **Add** and choose FreeGLUT's `include` folder. It should be the folder that contains the `GL` subfolder.
3. Still in **Search directories**, open the **Linker** subtab. Click **Add** and choose the matching architecture's FreeGLUT `lib` folder.
4. Click **OK** to save.

The project file already asks the linker for `freeglut` and `opengl32`; you should not need to add those again to the project.

The matching FreeGLUT runtime DLL must also be available when the program starts. Copy the DLL supplied with your package from its `bin` folder beside the built program in `bin\`, or add the DLL's folder to your Windows PATH. Use a DLL with the same architecture as your compiler and program.

### 5. Open and run the project

1. In File Explorer, open the folder you extracted or cloned.
2. Double-click `ComputerGraphics.cbp`. If Windows asks which app to use, choose Code::Blocks.
3. Wait for Code::Blocks to load the project. The left panel should show the project and its source files.
4. Press **F9** (Build and Run). You can also use **Build → Build and run**.
5. A separate dark graphics window should open. Click inside that graphics window before using its keyboard controls.

Here is a real screenshot of the project open in Code::Blocks:

![Computer Graphics project open in Code::Blocks](docs/setup/evidence/codeblocks-project-open.webp)

If the window opens but looks empty, press **1** for the first demonstration or right-click inside the graphics window to open the full task menu. The console window prints calculations and input prompts; it may be behind the graphics window, so bring it forward if you need to read it.

### Common setup errors

| What you see | What to check |
|---|---|
| “No compiler detected” | In **Settings → Compiler → Toolchain executables**, select **GNU GCC Compiler** and click **Auto-detect**. Install the MinGW Code::Blocks package if it still cannot find GCC. |
| `GL/freeglut.h: No such file or directory` | The FreeGLUT **Compiler** search path must point to the `include` folder containing `GL\freeglut.h`. |
| “undefined reference” mentioning `glut` or `freeglut` | Check that the FreeGLUT **Linker** search path points to the matching MinGW library folder and that you used a MinGW package, not an MSVC package. |
| The program says a FreeGLUT DLL is missing | Put the matching FreeGLUT DLL beside the executable in `bin\`, or add its folder to PATH. Check that both are 64-bit or both are 32-bit. |
| The graphics window is open but blank | Click the graphics window, press **1**, or right-click and choose a task. Check the console window for a prompt or error message. |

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
