# Computer Graphics Practical Project

This project contains the C++ programs for the ten computer graphics tasks. Follow this guide to open and run them on Windows with Code::Blocks.

## 1. Install Code::Blocks and GCC

Download the [Code::Blocks 25.03 MinGW installer](https://dappcdn.com/download/devtools/code-blocks?get=codeblocks-25.03mingw-setup.exe). It includes the GNU GCC compiler, which the project needs. You can also open the [official Code::Blocks download page](https://www.codeblocks.org/downloads/binaries/) and choose the Windows 64-bit installer with **MinGW** in its filename.

Run the installer and keep the default options. If Code::Blocks asks which compiler to use, select **GNU GCC Compiler**.

If Code::Blocks says **“No compiler detected”**, open **Settings → Compiler → Toolchain executables**, select **GNU GCC Compiler**, and click **Auto-detect**.

## 2. Download and extract the project

Download the [project ZIP](https://github.com/agapemiteu/computer-graphics-project/archive/refs/heads/main.zip), then:

1. Open your browser's **Downloads** list (often **Ctrl+J**) and choose **Show in folder** for the downloaded ZIP.
2. In File Explorer, right-click the ZIP and choose **Extract All…**.
3. In the extraction window, choose where to put the project (for example, **Documents**) and click **Extract**.
4. When extraction finishes, File Explorer may open the new folder automatically. If it does not, open **Documents** (or the location you chose), then double-click the new folder, usually named `computer-graphics-project-main`.
5. Inside that folder, locate `ComputerGraphics.cbp`. It should be alongside folders such as `src` and `include`. Do not open a `.cpp` file or the `src` folder.

Keep the project extracted. Do not open or build it from inside the ZIP.

### Open the project in Code::Blocks

**If double-clicking works:** double-click `ComputerGraphics.cbp`. Code::Blocks should open and load the project.

**If double-clicking does not open Code::Blocks:**

1. Start **Code::Blocks** from the Windows Start menu.
2. In Code::Blocks, choose **File → Open…**.
3. In the file window, go to the folder you extracted. For example, open **Documents → computer-graphics-project-main**.
4. Select `ComputerGraphics.cbp` (the project file), then click **Open**.
5. If the file window does not show `.cbp` files, change the file type filter to **Code::Blocks project files** or **All files**.
6. Wait for the project to load. In the left **Management** panel, expand **Projects** if needed; you should see **ComputerGraphics** and its source files.

If Windows asks which app should open `.cbp`, choose **Code::Blocks**. If it is not listed, choose **More apps → Look for another app on this PC**, then browse to the Code::Blocks installation folder and select `codeblocks.exe`.
## 3. Install FreeGLUT

FreeGLUT provides the graphics window used by this project. Download a **MinGW** package from the [Windows FreeGLUT packages page](https://www.transmissionzero.co.uk/software/freeglut-devel/). Choose the same architecture as Code::Blocks (64-bit if you installed the 64-bit MinGW version). Do not choose an MSVC package.

Extract FreeGLUT somewhere permanent. In Code::Blocks, open **Settings → Compiler → Search directories**:

- Under **Compiler**, add FreeGLUT's `include` folder (the folder containing `GL\freeglut.h`).
- Under **Linker**, add the matching `lib` folder.
- Click **OK** to save.

The project already includes the `freeglut` and `opengl32` linker settings. If Windows reports that a FreeGLUT DLL is missing when you run the program, copy the matching DLL from FreeGLUT's `bin` folder beside the program in the project's `bin` folder.

## Build and run

After the project has opened in Code::Blocks:

1. Check that **ComputerGraphics** and its source files appear in the left **Management** panel.
2. Press **F9** (or choose **Build → Build and run**).
3. Wait for the build to finish. A separate graphics window should appear.
4. Click inside the graphics window before using the controls.

![Computer Graphics project open in Code::Blocks](docs/setup/evidence/codeblocks-project-open.webp)

## Controls

- Press **1–9** to run a task demonstration.
- **Right-click** inside the graphics window to open the full task menu.
- Press **D** for custom DDA coordinates, **B** for custom first-octant Bresenham coordinates, or **G** for custom general Bresenham coordinates. Enter the numbers requested by the prompt, separated by spaces, then press **Enter**. You can type in the graphics input field or, on Windows, in the console.
- **C** clears the drawing. **Esc** exits the program.

If the graphics window is open but blank, click it and press **1** or right-click to choose a task. If the console is hidden behind it, bring the console window forward to see prompts and calculations.
