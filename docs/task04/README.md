# Task 4 — Bresenham in all eight octants

## Assignment requirement

Extend Bresenham beyond the first octant. Handle positive and negative directions, shallow and steep slopes, horizontal and vertical lines, reversed endpoints, and a zero-length line. The supplied validation set has 14 cases.

## General decision rule

Let `dx=|x2-x1|`, `dy=|y2-y1|`, `sx=sign(x2-x1)`, `sy=sign(y2-y1)`. Let `M=max(dx,dy)`, `m=min(dx,dy)`, and start with `p=2m-M`. Advance the dominant coordinate on every step. When `p >= 0`, also advance the minor coordinate and use `p += 2(m-M)`; otherwise use `p += 2m`. Apply the signs `sx` and `sy` to the coordinate moves. A zero-length segment produces one pixel.

Example for case 3, `(50,50) -> (30,90)`: `dx=20`, `dy=40`, `sx=-1`, `sy=+1`, `M=40`, `m=20`, `p0=0`. The y axis advances every iteration; a tie takes the extra x step.

## Assignment validation cases

| Case | Start | End | dx | dy | Expected pixels |
|---:|---:|---:|---:|---:|---:|
| 1 | (50,50) | (90,70) | 40 | 20 | 41 |
| 2 | (50,50) | (70,90) | 20 | 40 | 41 |
| 3 | (50,50) | (30,90) | 20 | 40 | 41 |
| 4 | (50,50) | (10,70) | 40 | 20 | 41 |
| 5 | (50,50) | (10,30) | 40 | 20 | 41 |
| 6 | (50,50) | (30,10) | 20 | 40 | 41 |
| 7 | (50,50) | (70,10) | 20 | 40 | 41 |
| 8 | (50,50) | (90,30) | 40 | 20 | 41 |
| 9 | (10,50) | (90,50) | 80 | 0 | 81 |
| 10 | (50,10) | (50,90) | 0 | 80 | 81 |
| 11 | (10,10) | (90,90) | 80 | 80 | 81 |
| 12 | (10,90) | (90,10) | 80 | 80 | 81 |
| 13 | (90,70) | (50,50) | 40 | 20 | 41 |
| 14 | (50,50) | (50,50) | 0 | 0 | 1 |

The screenshot shows the eight rays and the console reports PASS for all 14 cases, including the expected pixel counts.

## Run it

Choose Task 4 from the right-click menu. To view a particular case, choose it from the Task 4 submenu. The custom input option accepts any endpoint direction.

## Screenshot evidence

![Task 4 eight-octant plot and fourteen passing checks](evidence/task04-eight-octants.webp)

## Source and validation

- General algorithm and cases: [`src/task04.cpp`](../../src/task04.cpp)
- Assignment-wide calculations: [`docs/validation.md`](../validation.md)
