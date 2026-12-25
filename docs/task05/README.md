# Task 5 — Closed shapes

## Assignment requirement

Draw the perimeter of a triangle, rectangle, and arbitrary polygon using DDA and Bresenham. Each polygon has at least three vertices. Close the outline by drawing the last-to-first edge.

## Assignment vertex sets and pixel counts

| Shape | Vertices, in order | DDA perimeter pixels | Bresenham perimeter pixels |
|---|---|---:|---:|
| Triangle | (50,50), (150,50), (100,130) | 260 | 260 |
| Rectangle | (50,50), (200,50), (200,150), (50,150) | 500 | 500 |
| Five-vertex polygon | (100,50), (150,80), (130,140), (70,140), (50,80) | 280 | 280 |

Each consecutive vertex pair is rasterized, including the final edge back to the first vertex. The shared corner pixel is counted once in the assembled perimeter. The user can supply 3–30 vertices for another closed polygon.

## Screenshot evidence

The actual screenshots show the prescribed triangle with DDA and the five-vertex polygon with Bresenham. The console visible in both captures lists the pixel counts for the triangle, rectangle, and five-vertex polygon under both algorithms.

### Triangle — DDA

![Task 5 triangle drawn with DDA](evidence/task05-triangle-dda.webp)

### Five-vertex polygon — Bresenham

![Task 5 five-vertex polygon drawn with Bresenham](evidence/task05-polygon-bresenham.webp)

## Run it

Choose Task 5 from the right-click menu, select the shape, and choose DDA or Bresenham. The menu also includes custom polygon input.

## Source and validation

- Polygon perimeter generation and demonstrations: [`src/task05.cpp`](../../src/task05.cpp)
- Shared edge rasterizers: [`src/task01.cpp`](../../src/task01.cpp), [`src/task04.cpp`](../../src/task04.cpp)
- Assignment-wide calculations: [`docs/validation.md`](../validation.md)
