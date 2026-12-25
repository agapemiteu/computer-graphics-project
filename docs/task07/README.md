# Task 7 — Bresenham cross and intersection

## Assignment requirement

Draw two Bresenham lines crossing at the center. Show manual step tables for both lines, confirm the intersection, and count unique pixels without counting the shared intersection twice.

## Coordinates and decision values

Line 1: `(10,10) -> (50,50)`; `dx=40`, `dy=40`, `sx=+1`, `sy=+1`.

Line 2: `(50,10) -> (10,50)`; `dx=-40`, `dy=40`, `sx=-1`, `sy=+1`.

For both, `M=m=40` and `p0=2m-M=40`. The tie condition is met on each step, so both coordinates advance (with their respective signs) and the next decision value remains `40 + 2(40-40)=40`.

| Step | Line 1 pixel | Line 2 pixel | p after move |
|---:|---:|---:|---:|
| 0 | (10, 10) | (50, 10) | 40 | 40 |
| 1 | (11, 11) | (49, 11) | 40 | 40 |
| 2 | (12, 12) | (48, 12) | 40 | 40 |
| 3 | (13, 13) | (47, 13) | 40 | 40 |
| 4 | (14, 14) | (46, 14) | 40 | 40 |
| 5 | (15, 15) | (45, 15) | 40 | 40 |
| 6 | (16, 16) | (44, 16) | 40 | 40 |
| 7 | (17, 17) | (43, 17) | 40 | 40 |
| 8 | (18, 18) | (42, 18) | 40 | 40 |
| 9 | (19, 19) | (41, 19) | 40 | 40 |
| 10 | (20, 20) | (40, 20) | 40 | 40 |
| 11 | (21, 21) | (39, 21) | 40 | 40 |
| 12 | (22, 22) | (38, 22) | 40 | 40 |
| 13 | (23, 23) | (37, 23) | 40 | 40 |
| 14 | (24, 24) | (36, 24) | 40 | 40 |
| 15 | (25, 25) | (35, 25) | 40 | 40 |
| 16 | (26, 26) | (34, 26) | 40 | 40 |
| 17 | (27, 27) | (33, 27) | 40 | 40 |
| 18 | (28, 28) | (32, 28) | 40 | 40 |
| 19 | (29, 29) | (31, 29) | 40 | 40 |
| 20 | (30, 30) | (30, 30) | 40 | 40 |
| 21 | (31, 31) | (29, 31) | 40 | 40 |
| 22 | (32, 32) | (28, 32) | 40 | 40 |
| 23 | (33, 33) | (27, 33) | 40 | 40 |
| 24 | (34, 34) | (26, 34) | 40 | 40 |
| 25 | (35, 35) | (25, 35) | 40 | 40 |
| 26 | (36, 36) | (24, 36) | 40 | 40 |
| 27 | (37, 37) | (23, 37) | 40 | 40 |
| 28 | (38, 38) | (22, 38) | 40 | 40 |
| 29 | (39, 39) | (21, 39) | 40 | 40 |
| 30 | (40, 40) | (20, 40) | 40 | 40 |
| 31 | (41, 41) | (19, 41) | 40 | 40 |
| 32 | (42, 42) | (18, 42) | 40 | 40 |
| 33 | (43, 43) | (17, 43) | 40 | 40 |
| 34 | (44, 44) | (16, 44) | 40 | 40 |
| 35 | (45, 45) | (15, 45) | 40 | 40 |
| 36 | (46, 46) | (14, 46) | 40 | 40 |
| 37 | (47, 47) | (13, 47) | 40 | 40 |
| 38 | (48, 48) | (12, 48) | 40 | 40 |
| 39 | (49, 49) | (11, 49) | 40 | 40 |
| 40 | (50, 50) | (10, 50) | 40 | 40 |

The lines meet at `(30,30)`. Each line has 41 pixels, and the intersection is shared: `41 + 41 - 1 = 81` unique plotted pixels. The captured console confirms both manual tables agree, intersection `(30,30)`, and 81 unique pixels.

## Screenshot evidence

![Task 7 Bresenham cross and verified intersection](evidence/task07-cross.webp)

## Source and validation

- Cross construction and manual tables: [`src/task07.cpp`](../../src/task07.cpp)
- General Bresenham generator: [`src/task04.cpp`](../../src/task04.cpp)
- Assignment-wide calculations: [`docs/validation.md`](../validation.md)
