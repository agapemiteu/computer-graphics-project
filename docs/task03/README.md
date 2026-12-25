# Task 3 — DDA and Bresenham comparison

## Assignment requirement

Run DDA and first-octant Bresenham on the same line segments. Compare their generated pixel counts, common pixels, differing pixels, and endpoint correctness. Measure algorithm generation time separately from drawing and console output. The assignment requires at least 1,000 repetitions.

## Coordinate cases and comparison

The three assignment segments are:

| Case | Start | End | dx | dy | DDA pixels | Bresenham pixels | Shared | DDA only | Bresenham only | Endpoints |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| 1 | (10, 10) | (50, 30) | 40 | 20 | 41 | 41 | 41 | 0 | 0 | Both correct |
| 2 | (20, 15) | (60, 25) | 40 | 10 | 41 | 41 | 41 | 0 | 0 | Both correct |
| 3 | (30, 20) | (70, 55) | 40 | 35 | 41 | 41 | 41 | 0 | 0 | Both correct |

For each case, the two pixel sets are identical, so the symmetric difference is zero. Each line has 40 increments and includes both endpoints, giving 41 pixels.

## Timing

The program times pixel generation only; it does not include OpenGL drawing or console printing. The implementation performs between 1,000 and 2,000 repetitions per algorithm depending on line length.

The captured run shows, for the displayed comparison `(30,20) -> (70,55)`, 2,000 runs and these mean generation times:

| Algorithm | Mean time per run |
|---|---:|
| DDA | 6.23545 µs |
| Bresenham | 1.7658 µs |

These are measurements from that computer and run, not universal performance constants. The image is an actual screenshot and includes the comparison output and white shared-pixel overlay.

## Read the overlay

- Cyan: DDA-only pixels
- Orange: Bresenham-only pixels
- White: pixels shared by both algorithms

Because all three current comparisons have identical pixel sets, their overlay is white.

## Run it

Open the application menu and select **Task 3 — Algorithm comparison**. The app prints all three comparisons and shows the first overlay. The menu also lets you display individual examples or enter an allowed custom first-octant line.

## Screenshot evidence

![Task 3 algorithm comparison output](evidence/task03-comparison.webp)

## Source and validation

- Comparison and timing: [`src/task03.cpp`](../../src/task03.cpp)
- Shared line generators: [`src/task01.cpp`](../../src/task01.cpp) and [`src/task02.cpp`](../../src/task02.cpp)
- Assignment-wide calculations: [`docs/validation.md`](../validation.md)
