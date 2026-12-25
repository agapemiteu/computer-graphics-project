# Computer Graphics Practical Project

This project contains the C++ programs for the ten computer graphics tasks. Follow this guide to open and run them on Windows with Code::Blocks.

## 1. Install Code::Blocks and GCC

Download the [Code::Blocks 25.03 MinGW installer](https://dappcdn.com/download/devtools/code-blocks?get=codeblocks-25.03mingw-setup.exe). It includes the GNU GCC compiler, which the project needs. You can also open the [official Code::Blocks download page](https://www.codeblocks.org/downloads/binaries/) and choose the Windows 64-bit installer with **MinGW** in its filename.

Run the installer and keep the default options. If Code::Blocks asks which compiler to use, select **GNU GCC Compiler**.

If Code::Blocks says **“No compiler detected”**, open **Settings → Compiler → Toolchain executables**, select **GNU GCC Compiler**, and click **Auto-detect**.

## 2. Download and extract the project

Download the [project ZIP](https://github.com/agapemiteu/computer-graphics-project/archive/refs/heads/main.zip), then:

1. Right-click the downloaded ZIP and choose **Extract All…**.
2. Choose a location you can find again, such as your **Documents** folder.
3. Open the extracted folder. You should see `ComputerGraphics.cbp` and folders including `src` and `include`.

Keep the project extracted. Do not open or build it from inside the ZIP.

## 3. Install FreeGLUT

FreeGLUT provides the graphics window used by this project. Download a **MinGW** package from the [Windows FreeGLUT packages page](https://www.transmissionzero.co.uk/software/freeglut-devel/). Choose the same architecture as Code::Blocks (64-bit if you installed the 64-bit MinGW version). Do not choose an MSVC package.

Extract FreeGLUT somewhere permanent. In Code::Blocks, open **Settings → Compiler → Search directories**:

- Under **Compiler**, add FreeGLUT's `include` folder (the folder containing `GL\freeglut.h`).
- Under **Linker**, add the matching `lib` folder.
- Click **OK** to save.

The project already includes the `freeglut` and `opengl32` linker settings. If Windows reports that a FreeGLUT DLL is missing when you run the program, copy the matching DLL from FreeGLUT's `bin` folder beside the program in the project's `bin` folder.

## 4. Build and run

1. In File Explorer, double-click `ComputerGraphics.cbp` in the extracted project folder. If asked, choose Code::Blocks.
2. Wait for the project and its source files to appear in the left panel.
3. Press **F9** (or choose **Build → Build and run**).
4. Click inside the graphics window before using the controls.

![Computer Graphics project open in Code::Blocks](docs/setup/evidence/codeblocks-project-open.webp)

## Controls

- Press **1–9** to run a task demonstration.
- **Right-click** inside the graphics window to open the full task menu.
- Press **D** for custom DDA coordinates, **B** for custom first-octant Bresenham coordinates, or **G** for custom general Bresenham coordinates. Enter the numbers requested by the prompt, separated by spaces, then press **Enter**. You can type in the graphics input field or, on Windows, in the console.
- **C** clears the drawing. **Esc** exits the program.

If the graphics window is open but blank, click it and press **1** or right-click to choose a task. If the console is hidden behind it, bring the console window forward to see prompts and calculations.
