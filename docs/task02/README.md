# Task 2 — First-octant Bresenham line drawing

## Assignment requirement

Implement Bresenham's line-drawing algorithm for the first octant, where the endpoints are ordered so that `0 < dy < dx`. Show the initial decision parameter and each update, and plot the chosen pixels. The assignment specifies these three examples:

| Case | Start | End |
|---|---:|---:|
| 1 | (10, 10) | (50, 30) |
| 2 | (20, 15) | (60, 25) |
| 3 | (30, 20) | (70, 55) |

## Algorithm

For each line, calculate:

```text
dx = x2 - x1
dy = y2 - y1
p0 = 2dy - dx
```

At each step, x increases by one. If `p < 0`, choose E = `(x+1, y)` and set `p = p + 2dy`. Otherwise choose NE = `(x+1, y+1)` and set `p = p + 2(dy-dx)`. This implementation sends a tie (`p = 0`) to NE. Both endpoints are included.

## Worked decision table — Case 1

Input: `(10, 10) -> (50, 30)`

```text
dx = 50 - 10 = 40
dy = 30 - 10 = 20
0 < 20 < 40, so this line is in the first octant
initial p = 2(20) - 40 = 0
E update  = p + 2dy       = p + 40
NE update = p + 2(dy-dx)  = p - 40
```

| Step | p before | Move | Selected pixel | p after |
|---:|---:|:---:|---:|---:|
| 0 | — | Start | (10, 10) | 0 |
| 1 | 0 | NE | (11, 11) | -40 |
| 2 | -40 | E | (12, 11) | 0 |
| 3 | 0 | NE | (13, 12) | -40 |
| 4 | -40 | E | (14, 12) | 0 |
| 5 | 0 | NE | (15, 13) | -40 |
| 6 | -40 | E | (16, 13) | 0 |
| 7 | 0 | NE | (17, 14) | -40 |
| 8 | -40 | E | (18, 14) | 0 |
| 9 | 0 | NE | (19, 15) | -40 |
| 10 | -40 | E | (20, 15) | 0 |
| 11 | 0 | NE | (21, 16) | -40 |
| 12 | -40 | E | (22, 16) | 0 |
| 13 | 0 | NE | (23, 17) | -40 |
| 14 | -40 | E | (24, 17) | 0 |
| 15 | 0 | NE | (25, 18) | -40 |
| 16 | -40 | E | (26, 18) | 0 |
| 17 | 0 | NE | (27, 19) | -40 |
| 18 | -40 | E | (28, 19) | 0 |
| 19 | 0 | NE | (29, 20) | -40 |
| 20 | -40 | E | (30, 20) | 0 |
| 21 | 0 | NE | (31, 21) | -40 |
| 22 | -40 | E | (32, 21) | 0 |
| 23 | 0 | NE | (33, 22) | -40 |
| 24 | -40 | E | (34, 22) | 0 |
| 25 | 0 | NE | (35, 23) | -40 |
| 26 | -40 | E | (36, 23) | 0 |
| 27 | 0 | NE | (37, 24) | -40 |
| 28 | -40 | E | (38, 24) | 0 |
| 29 | 0 | NE | (39, 25) | -40 |
| 30 | -40 | E | (40, 25) | 0 |
| 31 | 0 | NE | (41, 26) | -40 |
| 32 | -40 | E | (42, 26) | 0 |
| 33 | 0 | NE | (43, 27) | -40 |
| 34 | -40 | E | (44, 27) | 0 |
| 35 | 0 | NE | (45, 28) | -40 |
| 36 | -40 | E | (46, 28) | 0 |
| 37 | 0 | NE | (47, 29) | -40 |
| 38 | -40 | E | (48, 29) | 0 |
| 39 | 0 | NE | (49, 30) | -40 |
| 40 | -40 | E | (50, 30) | 0 |

The line has 41 pixels. Starting at `p=0`, the first tie selects NE; the next decision selects E. That pair repeats 20 times, ending at `(50,30)`.

## Calculations for the other required cases

| Case | dx | dy | Slope dy/dx | Initial p | E update | NE update | Pixel count |
|---|---:|---:|---:|---:|---:|---:|---:|
| 2: (20,15) → (60,25) | 40 | 10 | 0.25 | -20 | p + 20 | p - 60 | 41 |
| 3: (30,20) → (70,55) | 40 | 35 | 0.875 | 30 | p + 70 | p - 10 | 41 |

For each case, the user can select the corresponding demonstration in the Task 2 menu. The general input option accepts custom endpoints only when `0 < dy < dx`.

## Screenshot evidence

This direct Code::Blocks screenshot shows the Task 2 window plotting the first required line. The console was scrolled, so the screenshot shows later decision rows rather than the beginning of the calculation. The complete first-case table is transcribed above from the assignment coordinates and Bresenham recurrence.

![Task 2 first-octant Bresenham run](evidence/task02-first-octant.webp)

## Source and verification

- Algorithm and three assignment examples: [`src/task02.cpp`](../../src/task02.cpp)
- Independent task checks: [`tests/link.cpp`](../../tests/link.cpp)
- Full assignment calculation notes: [`docs/validation.md`](../validation.md)
