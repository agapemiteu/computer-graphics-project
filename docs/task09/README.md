# Task 9 — Styled rectangle

## Assignment requirement

Draw a rectangle perimeter using DDA and Bresenham with solid, dashed, and dotted styles. Use the specified 5/3 dash-gap pattern and 1/3 dot-gap pattern, then allow the user to supply custom dash and gap lengths.

## Assignment rectangle and counts

Opposite corners: `(50,50)` and `(200,150)`. The other corners are `(200,50)` and `(50,150)`. Its width is 150, height is 100, and the continuous pixel perimeter contains `2(150)+2(100)=500` pixels after shared corners are counted once.

| Algorithm | Style | Pattern (on/off pixels) | Perimeter pixels | Displayed | Omitted |
|---|---|---:|---:|---:|---:|
| DDA | Solid | Always on | 500 | 500 | 0 |
| DDA | Dashed | 5/3 | 500 | 314 | 186 |
| DDA | Dotted | 1/3 | 500 | 125 | 375 |
| Bresenham | Solid | Always on | 500 | 500 | 0 |
| Bresenham | Dashed | 5/3 | 500 | 314 | 186 |
| Bresenham | Dotted | 1/3 | 500 | 125 | 375 |

The style is applied continuously around the assembled perimeter, including across corners. A custom example shown in the second screenshot uses corners `(10,20)` and `(90,80)`, with a 5/3 pattern: perimeter 280, 175 displayed, and 105 omitted.

## Screenshot evidence

The first capture shows the assignment rectangle with DDA dashed style and the console counts for both algorithms and all three styles. The second capture shows a custom coordinate rectangle and custom dash-gap entry.

### Assignment rectangle — DDA dashed

![Task 9 assignment rectangle and style counts](evidence/task09-assignment-styles.webp)

### Custom rectangle and dash-gap

![Task 9 custom rectangle with coordinates and 5/3 dash-gap](evidence/task09-custom-pattern.webp)

## Run it

Choose Task 9, select DDA or Bresenham and a style. For custom coordinates, enter `x1 y1 x2 y2`. For custom dash and gap, enter the two opposite corners followed by positive dash and gap lengths.

## Source and validation

- Rectangle and pattern generation: [`src/task09.cpp`](../../src/task09.cpp)
- Shared polygon and line algorithms: [`src/task05.cpp`](../../src/task05.cpp), [`src/task01.cpp`](../../src/task01.cpp), [`src/task04.cpp`](../../src/task04.cpp)
- Assignment-wide calculations: [`docs/validation.md`](../validation.md)
