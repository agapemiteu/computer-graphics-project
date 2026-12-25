# Task 1 — DDA line drawing

## Assignment requirement

Implement the Digital Differential Analyzer (DDA) line algorithm. The user supplies the two endpoints. Calculate the signed differences, number of steps, coordinate increments, and rounded pixel coordinates; print the calculations and plot the pixels with `GL_POINTS`.

The assignment asks for at least four line cases. This project includes positive slope, negative slope, horizontal, vertical, and coincident endpoints. The custom input below also demonstrates that endpoints are not fixed to the examples.

## Algorithm

For endpoints `(x1, y1)` and `(x2, y2)`:

```text
dx = x2 - x1
dy = y2 - y1
steps = max(|dx|, |dy|)
x increment = dx / steps
y increment = dy / steps
```

Starting from `(x1, y1)`, add the increments once per step and round each calculated coordinate to the nearest integer. Include both endpoints, so the line contains `steps + 1` pixels. If both endpoints are the same, draw that one pixel and avoid division by zero.

## Custom coordinate example

Input: `(2, 3) -> (8, 6)`

```text
dx = 8 - 2 = 6
dy = 6 - 3 = 3
steps = max(6, 3) = 6
x increment = 6 / 6 = 1
y increment = 3 / 6 = 0.5
```

| Step | Calculated x | Calculated y | Rounded pixel |
|---:|---:|---:|---:|
| 0 | 2.000 | 3.000 | (2, 3) |
| 1 | 3.000 | 3.500 | (3, 4) |
| 2 | 4.000 | 4.000 | (4, 4) |
| 3 | 5.000 | 4.500 | (5, 5) |
| 4 | 6.000 | 5.000 | (6, 5) |
| 5 | 7.000 | 5.500 | (7, 6) |
| 6 | 8.000 | 6.000 | (8, 6) |

Halfway values round away from zero, matching the program's rounding rule. The output has seven pixels, including both endpoints.

## Required demonstration cases

| Case | Start | End | dx | dy | Steps | x increment | y increment | Pixel count |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Positive slope | (20, 20) | (90, 55) | 70 | 35 | 70 | 1 | 0.5 | 71 |
| Negative slope | (20, 110) | (90, 75) | 70 | -35 | 70 | 1 | -0.5 | 71 |
| Horizontal | (20, 150) | (90, 150) | 70 | 0 | 70 | 1 | 0 | 71 |
| Vertical | (140, 20) | (140, 90) | 0 | 70 | 70 | 0 | 1 | 71 |
| Coincident endpoints | (180, 150) | (180, 150) | 0 | 0 | 0 | — | — | 1 |

## Run it

1. Launch the project and focus the graphics window.
2. Press `D` for custom DDA input.
3. Enter four integers in this order: `x1 y1 x2 y2`. For this example, enter `2 3 8 6`.
4. Press Enter. The graphics window plots the line and the console prints the step table.
5. Press `1` to display the assignment demonstration cases.

## Screenshot evidence

This is a direct screenshot from the working Code::Blocks run. The second custom input shown is `2 3 8 6`; the console table and plotted pixels are visible.

![Task 1 custom DDA run](evidence/task01-custom-dda.webp)

## Source and verification

- Algorithm: [`src/task01.cpp`](../../src/task01.cpp)
- DDA pixel checks: [`tests/task01.cpp`](../../tests/task01.cpp)
- Assignment calculations across tasks: [`docs/validation.md`](../validation.md)

The unit checks cover positive, negative, horizontal, vertical, coincident, reversed, and translated lines, including endpoint and pixel-sequence checks. The screenshot above documents the custom-coordinate run; it is not presented as a screenshot of every demonstration case.
