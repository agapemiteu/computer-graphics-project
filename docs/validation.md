# Practical assignment — calculations and validation

This document records the mathematical method, chosen cases, and expected results. The program prints actual results when each task is selected. Take screenshots of those actual outputs in Code::Blocks for the submission; the grids below are independent manual plots, not program screenshots.

## Task 1 — DDA

For endpoints (x1,y1) and (x2,y2), dx=x2−x1 and dy=y2−y1. The number of increments is max(|dx|,|dy|). Dividing each signed difference by that number gives the x and y increments. Start at (x1,y1), successively add the coordinate increments (re-anchor from the start every 32 steps to control accumulated floating-point error), and round both coordinates to the nearest integer (halfway values round away from zero). Include both endpoints: N increments give N+1 pixels. For coincident endpoints return one pixel without division.

| Condition | Start | End | dx | dy | Steps | x increment | y increment | Pixels |
|---|---|---|---:|---:|---:|---:|---:|---:|
| Positive | (20,20) | (90,55) | 70 | 35 | 70 | 1 | 0.5 | 71 |
| Negative | (20,110) | (90,75) | 70 | −35 | 70 | 1 | −0.5 | 71 |
| Horizontal | (20,150) | (90,150) | 70 | 0 | 70 | 1 | 0 | 71 |
| Vertical | (140,20) | (140,90) | 0 | 70 | 70 | 0 | 1 | 71 |
| Coincident | (180,150) | (180,150) | 0 | 0 | 0 | — | — | 1 |

Press 1 for the demonstrations. Press D and enter `2 3 8 6` to reproduce the tested custom line. Its pixels are (2,3), (3,4), (4,4), (5,5), (6,5), (7,6), (8,6).

## Task 2 — First-octant Bresenham

For 0 < dy < dx, the initial decision parameter is p=2dy−dx. For each x increment, choose E=(x+1,y) if p<0 and update p+=2dy; otherwise choose NE=(x+1,y+1) and update p+=2(dy−dx). Only integer operations select pixels. A tie (p=0) chooses NE. The console shows the parameter before and after each decision.

| Start | End | dx | dy | Slope | Initial p | Pixels |
|---|---|---:|---:|---:|---:|---:|
| (10,10) | (50,30) | 40 | 20 | 0.5 | 0 | 41 |
| (20,15) | (60,25) | 40 | 10 | 0.25 | −20 | 41 |
| (30,20) | (70,55) | 40 | 35 | 0.875 | 30 | 41 |

All three exact sequences are checked against a separate rational-rounding reference in tests/link.cpp. Press 2 for the three lines and B for custom first-octant coordinates.

## Task 3 — Comparison

Select a line and DDA only, Bresenham only, or the three-colour overlay in the menu. Cyan = DDA only; orange = Bresenham only; white = common. For each case these two algorithms agree because all three slopes are exactly representable in binary and their tie-breaking agrees for these positive coordinates.

| Line | DDA pixels | Bresenham pixels | Shared | DDA only | Bresenham only | Endpoints |
|---|---:|---:|---:|---:|---:|---|
| (10,10) → (50,30) | 41 | 41 | 41 | 0 | 0 | Correct |
| (20,15) → (60,25) | 41 | 41 | 41 | 0 | 0 | Correct |
| (30,20) → (70,55) | 41 | 41 | 41 | 0 | 0 | Correct |

Different tie choices or floating-point accumulation can yield different pixels for other cases. Bresenham chooses using integer additions/comparisons, while DDA uses floating-point increments and rounding. The application measures 1,000–2,000 repetitions per algorithm per line (never fewer than the lecturer’s required 1,000) and reports average generation time in microseconds, excluding console output and drawing. Measurements include vector construction; record the actual timings on the assessment computer rather than assuming one is always faster.

## Task 4 — Eight octants

Use absolute differences dx and dy, signed increments sx and sy, M=max(dx,dy), m=min(dx,dy). The dominant axis advances every iteration; the other advances only if p≥0. Initial p=2m−M. If p≥0, an additional minor-axis move occurs and p+=2(m−M); otherwise p+=2m. A zero-length line skips the loop. Reversed endpoints still produce the correct ordered endpoints; halfway ties need not pick the same interior pixels as the forward direction.

| Case | Start | End | Expected pixels |
|---|---|---|---:|
| 1 | (50, 50) | (90, 70) | 41 |
| 2 | (50, 50) | (70, 90) | 41 |
| 3 | (50, 50) | (30, 90) | 41 |
| 4 | (50, 50) | (10, 70) | 41 |
| 5 | (50, 50) | (10, 30) | 41 |
| 6 | (50, 50) | (30, 10) | 41 |
| 7 | (50, 50) | (70, 10) | 41 |
| 8 | (50, 50) | (90, 30) | 41 |
| 9 | (10, 50) | (90, 50) | 81 |
| 10 | (50, 10) | (50, 90) | 81 |
| 11 | (10, 10) | (90, 90) | 81 |
| 12 | (10, 90) | (90, 10) | 81 |
| 13 | (90, 70) | (50, 50) | 41 |
| 14 | (50, 50) | (50, 50) | 1 |

Press 4 to plot eight rays together and print the checks for all 14 cases. Each case is independently selectable from the right-click menu. G accepts custom endpoints.

## Task 5 — Closed shapes

Call the chosen line generator for every consecutive pair of vertices, including the final-to-first edge. Exclude the final pixel on each edge because the next edge includes that corner. This gives a continuous perimeter for Task 9.

| Shape | Vertices | Perimeter pixels (either algorithm) |
|---|---|---:|
| Triangle | (50,50), (150,50), (100,130) | 260 |
| Rectangle | (50,50), (200,50), (200,150), (50,150) | 500 |
| Pentagon | (100,50), (150,80), (130,140), (70,140), (50,80) | 280 |

Use the Task 5 menu to select each of the six shape/algorithm combinations, or enter 3–30 vertices. A custom polygon is closed automatically. If a polygon self-intersects, a shared intersection can appear twice in the traversal; only adjacent corner duplication is removed.

## Task 6 — Manual DDA validation

A=(20,10), B=(30,18). dx=10, dy=8, slope=0.8, steps=10, x increment=1, y increment=0.8.

| Iteration | Calculated x | Calculated y | Rounded x | Rounded y | Selected pixel |
|---:|---:|---:|---:|---:|---|
| 0 | 20.0 | 10.0 | 20 | 10 | (20,10) |
| 1 | 21.0 | 10.8 | 21 | 11 | (21,11) |
| 2 | 22.0 | 11.6 | 22 | 12 | (22,12) |
| 3 | 23.0 | 12.4 | 23 | 12 | (23,12) |
| 4 | 24.0 | 13.2 | 24 | 13 | (24,13) |
| 5 | 25.0 | 14.0 | 25 | 14 | (25,14) |
| 6 | 26.0 | 14.8 | 26 | 15 | (26,15) |
| 7 | 27.0 | 15.6 | 27 | 16 | (27,16) |
| 8 | 28.0 | 16.4 | 28 | 16 | (28,16) |
| 9 | 29.0 | 17.2 | 29 | 17 | (29,17) |
| 10 | 30.0 | 18.0 | 30 | 18 | (30,18) |

Manual Cartesian grid (# = selected pixel, positive y upward):

```text
18 | . . . . . . . . . . #
17 | . . . . . . . . . # .
16 | . . . . . . . # # . .
15 | . . . . . . # . . . .
14 | . . . . . # . . . . .
13 | . . . . # . . . . . .
12 | . . # # . . . . . . .
11 | . # . . . . . . . . .
10 | # . . . . . . . . . .
   + - - - - - - - - - - - 
     0 1 2 3 4 5 6 7 8 9 0
     x = 20 ... 30
```

Press 6. The software compares every generated pixel against the manual list; all 11 match in the regression test. No discrepancy was found for this case. Floating-point rounding can matter at half-pixel boundaries; this example avoids such boundaries.

## Task 7 — Manual Bresenham validation

Line 1: signed dx=40, dy=40, sx=+1, sy=+1. Line 2: signed dx=−40, dy=40, sx=−1, sy=+1. Both have M=m=40 and initial p=40. Every move changes both coordinates and p+=2(40−40)=0. Thus p stays at 40. The two tables below use the same generalized recurrence but are independently computed from the slopes +1 and −1.

### Line 1

| Iteration | p before | Selected pixel | p after |
|---:|---:|---|---:|
| 0 | — | (10,10) | 40 |
| 1 | 40 | (11,11) | 40 |
| 2 | 40 | (12,12) | 40 |
| 3 | 40 | (13,13) | 40 |
| 4 | 40 | (14,14) | 40 |
| 5 | 40 | (15,15) | 40 |
| 6 | 40 | (16,16) | 40 |
| 7 | 40 | (17,17) | 40 |
| 8 | 40 | (18,18) | 40 |
| 9 | 40 | (19,19) | 40 |
| 10 | 40 | (20,20) | 40 |
| 11 | 40 | (21,21) | 40 |
| 12 | 40 | (22,22) | 40 |
| 13 | 40 | (23,23) | 40 |
| 14 | 40 | (24,24) | 40 |
| 15 | 40 | (25,25) | 40 |
| 16 | 40 | (26,26) | 40 |
| 17 | 40 | (27,27) | 40 |
| 18 | 40 | (28,28) | 40 |
| 19 | 40 | (29,29) | 40 |
| 20 | 40 | (30,30) | 40 |
| 21 | 40 | (31,31) | 40 |
| 22 | 40 | (32,32) | 40 |
| 23 | 40 | (33,33) | 40 |
| 24 | 40 | (34,34) | 40 |
| 25 | 40 | (35,35) | 40 |
| 26 | 40 | (36,36) | 40 |
| 27 | 40 | (37,37) | 40 |
| 28 | 40 | (38,38) | 40 |
| 29 | 40 | (39,39) | 40 |
| 30 | 40 | (40,40) | 40 |
| 31 | 40 | (41,41) | 40 |
| 32 | 40 | (42,42) | 40 |
| 33 | 40 | (43,43) | 40 |
| 34 | 40 | (44,44) | 40 |
| 35 | 40 | (45,45) | 40 |
| 36 | 40 | (46,46) | 40 |
| 37 | 40 | (47,47) | 40 |
| 38 | 40 | (48,48) | 40 |
| 39 | 40 | (49,49) | 40 |
| 40 | 40 | (50,50) | 40 |

### Line 2

| Iteration | p before | Selected pixel | p after |
|---:|---:|---|---:|
| 0 | — | (50,10) | 40 |
| 1 | 40 | (49,11) | 40 |
| 2 | 40 | (48,12) | 40 |
| 3 | 40 | (47,13) | 40 |
| 4 | 40 | (46,14) | 40 |
| 5 | 40 | (45,15) | 40 |
| 6 | 40 | (44,16) | 40 |
| 7 | 40 | (43,17) | 40 |
| 8 | 40 | (42,18) | 40 |
| 9 | 40 | (41,19) | 40 |
| 10 | 40 | (40,20) | 40 |
| 11 | 40 | (39,21) | 40 |
| 12 | 40 | (38,22) | 40 |
| 13 | 40 | (37,23) | 40 |
| 14 | 40 | (36,24) | 40 |
| 15 | 40 | (35,25) | 40 |
| 16 | 40 | (34,26) | 40 |
| 17 | 40 | (33,27) | 40 |
| 18 | 40 | (32,28) | 40 |
| 19 | 40 | (31,29) | 40 |
| 20 | 40 | (30,30) | 40 |
| 21 | 40 | (29,31) | 40 |
| 22 | 40 | (28,32) | 40 |
| 23 | 40 | (27,33) | 40 |
| 24 | 40 | (26,34) | 40 |
| 25 | 40 | (25,35) | 40 |
| 26 | 40 | (24,36) | 40 |
| 27 | 40 | (23,37) | 40 |
| 28 | 40 | (22,38) | 40 |
| 29 | 40 | (21,39) | 40 |
| 30 | 40 | (20,40) | 40 |
| 31 | 40 | (19,41) | 40 |
| 32 | 40 | (18,42) | 40 |
| 33 | 40 | (17,43) | 40 |
| 34 | 40 | (16,44) | 40 |
| 35 | 40 | (15,45) | 40 |
| 36 | 40 | (14,46) | 40 |
| 37 | 40 | (13,47) | 40 |
| 38 | 40 | (12,48) | 40 |
| 39 | 40 | (11,49) | 40 |
| 40 | 40 | (10,50) | 40 |

The lines satisfy y=x and y=60−x, so they intersect at (30,30). Unique pixels = 41+41−1=81.

Manual Cartesian grid (A = line 1, B = line 2, X = intersection):

```text
50 | B.......................................A
49 | .B.....................................A.
48 | ..B...................................A..
47 | ...B.................................A...
46 | ....B...............................A....
45 | .....B.............................A.....
44 | ......B...........................A......
43 | .......B.........................A.......
42 | ........B.......................A........
41 | .........B.....................A.........
40 | ..........B...................A..........
39 | ...........B.................A...........
38 | ............B...............A............
37 | .............B.............A.............
36 | ..............B...........A..............
35 | ...............B.........A...............
34 | ................B.......A................
33 | .................B.....A.................
32 | ..................B...A..................
31 | ...................B.A...................
30 | ....................X....................
29 | ...................A.B...................
28 | ..................A...B..................
27 | .................A.....B.................
26 | ................A.......B................
25 | ...............A.........B...............
24 | ..............A...........B..............
23 | .............A.............B.............
22 | ............A...............B............
21 | ...........A.................B...........
20 | ..........A...................B..........
19 | .........A.....................B.........
18 | ........A.......................B........
17 | .......A.........................B.......
16 | ......A...........................B......
15 | .....A.............................B.....
14 | ....A...............................B....
13 | ...A.................................B...
12 | ..A...................................B..
11 | .A.....................................B.
10 | A.......................................B
   + -----------------------------------------
     10        20        30        40        50
```

Press 7 to see the actual cross and both decision tables. The tests confirm the 82 ordered selections, shared intersection, and 81 unique pixels.

## Task 8 — Regular hexagon

For k=0,…,5, theta=60°k, x=100+50cos(theta), y=100+50sin(theta). Radius 50 and central angle 60° give theoretical side length 2R sin(30°)=50.

| Vertex | Angle | Exact x | Exact y | Rounded coordinate |
|---|---:|---:|---:|---|
| 1 | 0° | 150.0000 | 100.0000 | (150, 100) |
| 2 | 60° | 125.0000 | 143.3013 | (125, 143) |
| 3 | 120° | 75.0000 | 143.3013 | (75, 143) |
| 4 | 180° | 50.0000 | 100.0000 | (50, 100) |
| 5 | 240° | 75.0000 | 56.6987 | (75, 57) |
| 6 | 300° | 125.0000 | 56.6987 | (125, 57) |

The decimals are approximations to the exact trigonometric expressions.

| Side | Rounded-vertex distance | Theoretical |
|---|---:|---:|
| 1–2 | 49.7393 | 50 |
| 2–3 | 50.0000 | 50 |
| 3–4 | 49.7393 | 50 |
| 4–5 | 49.7393 | 50 |
| 5–6 | 50.0000 | 50 |
| 6–1 | 49.7393 | 50 |

Both outlines use the Task 5 perimeter function on the calculated vertices. To supply the six manually calculated vertices explicitly, select Task 5 → DDA or Bresenham → Custom vertices and enter `150 100 125 143 75 143 50 100 75 57 125 57`. Task 8 also provides optional custom center and radius input (e.g. `0 0 40`); this does not replace the required example. Menu Task 8 allows DDA, Bresenham, or overlay views; the console prints shared and differing pixel counts. Side rounding slightly shortens four slanted sides while the two horizontal sides remain exactly 50.

## Task 9 — Line styles

For a boundary with N pixels, maintain one counter i starting at 0 and continuing across all corners. A pixel is selected if i mod (dash+gap)<dash. The prescribed rectangle has 2(150+100)=500 unique perimeter pixels.

| Style | Pattern | Displayed | Omitted |
|---|---|---:|---:|
| Solid | Always | 500 | 0 |
| Dashed | 5 on, 3 off | 314 | 186 |
| Dotted | 1 on, 3 off | 125 | 375 |
| Custom example | 2 on, 2 off | 250 | 250 |

Both algorithms generate identical axis-aligned boundaries. Select each pattern for each algorithm in the Task 9 menu; custom dash/gap are also supported. The pixel path is never restarted at a corner. To test a different rectangle, select Task 9 → your algorithm → Custom rectangle coordinates → your style. Enter two opposite corners (e.g. `10 20 90 80`) and, for a custom pattern, append dash and gap (e.g. `10 20 90 80 5 3`). The prescribed rectangle remains the default.

## Task 10 — Integration and assessment

One OpenGL window. Right-click to show the numbered menu (1–9 tasks, 10 clear, 11 exit). Use the corresponding submenus for custom coordinate input and display options. Keyboard 1–9 runs demonstrations; D, B, and G open DDA, first-octant, and generalized line input. Use Enter to submit, Backspace to edit, Esc to cancel input or exit, C to clear.

During the practical assessment:

1. Demonstrate all menu options and show the console calculations.
2. For Task 3 record the measured timings for every tested line.
3. Capture the graphical results for every prescribed case, and console tables for Tasks 1, 2, 6, 7, and 8.
4. Include these manual tables and grids in the report alongside actual screenshots.

The program uses GL_POINTS for line and shape pixels. The renderer fits the view to the current scene at equal horizontal/vertical scale; the underlying coordinates do not change. The on-screen text is for navigation only. The input range is −10,000 to 10,000; custom polygons support 3–30 vertices. All regression checks passed in the Linux C++ environment; the actual Windows Code::Blocks presentation and screenshots still need confirmation.
