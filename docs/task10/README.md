# Task 10 — Integrated application menu

## Assignment requirement

Bring the preceding drawing tasks into one application with a menu so a user can select and run each task from the same program. The final task is the integration and navigation check rather than a new raster algorithm.

## Available controls

| User action | Result |
|---|---|
| Right-click the graphics window | Opens the full task and options menu |
| Press 1–9 | Runs the corresponding task demonstration |
| Press D | Starts custom DDA endpoint input |
| Press B | Starts custom first-octant Bresenham endpoint input |
| Press G | Starts custom generalized Bresenham endpoint input |
| Press C | Clears the current drawing |
| Press Esc | Exits the application |

Task submenus include algorithm choices and custom inputs for the polygon, hexagon, rectangle, and line-style work. Numeric input is space-separated. The app validates input and shows a message when the values do not meet the selected task's rules. The graphics window remains usable while input is entered there; on Windows, the console is also supported.

## Integration checklist

- [x] The one program dispatches Tasks 1–9 through the shared `demo` entry point.
- [x] The graphics window exposes the task menu and keyboard shortcuts.
- [x] The shared renderer plots algorithm-generated pixels with `GL_POINTS`.
- [x] Custom inputs are validated before a scene is drawn.
- [x] Clear and exit controls are available.
- [ ] Add a fresh screenshot of the final integrated menu in the actual Code::Blocks run.

## Screenshot evidence

A suitable Task 10 screenshot is not in the current evidence set. Please capture the running graphics window with its right-click menu open and send it here; that capture can be added without substituting an illustration or an older screen.

## Source

- Menu, input, and application integration: [`src/main.cpp`](../../src/main.cpp)
- Task dispatch: [`src/task10.cpp`](../../src/task10.cpp)
- Task list and run instructions: [`README.md`](../../README.md)
