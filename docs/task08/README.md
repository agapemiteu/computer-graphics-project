# Task 8 — Regular hexagon

## Assignment requirement

Generate a regular hexagon centered at a chosen point. Calculate six vertices at 60-degree angle intervals, round the coordinates to pixels, and draw the outline with DDA and Bresenham. Show side lengths and compare the generated outlines.

## Assignment values and vertex calculations

Center `(100,100)`; radius `r=50`. For vertex number `k=0..5`, use `theta=60k°`, `x=100+50cos(theta)`, and `y=100+50sin(theta)`.

| Vertex | Angle | Exact x | Exact y | Rounded vertex |
|---:|---:|---:|---:|---:|
| 1 | 0° | 150.0000 | 100.0000 | (150,100) |
| 2 | 60° | 125.0000 | 143.3013 | (125,143) |
| 3 | 120° | 75.0000 | 143.3013 | (75,143) |
| 4 | 180° | 50.0000 | 100.0000 | (50,100) |
| 5 | 240° | 75.0000 | 56.6987 | (75,57) |
| 6 | 300° | 125.0000 | 56.6987 | (125,57) |

The theoretical side length is 50. Rounding the vertices gives measured side lengths:

| Side | Length |
|---:|---:|
| 1 | 49.7393 |
| 2 | 50.0000 |
| 3 | 49.7393 |
| 4 | 49.7393 |
| 5 | 50.0000 |
| 6 | 49.7393 |

Both rasterizers produce 272 perimeter pixels for this rounded polygon; all 272 are shared and the symmetric difference is 0. This is expected here because both algorithms select the same pixels for these edges.

## Screenshot evidence

![Task 8 regular hexagon overlay and vertex calculations](evidence/task08-hexagon.webp)

## Run it

Choose Task 8 and select the center/radius or custom-center/radius option. For the assignment values, enter `100 100 50` if using custom input.

## Source and validation

- Vertex generation, side lengths, and overlay: [`src/task08.cpp`](../../src/task08.cpp)
- Closed polygon perimeter: [`src/task05.cpp`](../../src/task05.cpp)
- Assignment-wide calculations: [`docs/validation.md`](../validation.md)
