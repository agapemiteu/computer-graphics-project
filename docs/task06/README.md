# Task 6 — Manual DDA validation

## Assignment requirement

Manually calculate the pixels for a line, draw the same line in the program, and compare each selected pixel. The assignment line is A=(20,10) to B=(30,18).

## Hand calculation

```text
dx = 30 - 20 = 10
dy = 18 - 10 = 8
steps = max(10, 8) = 10
x increment = 10 / 10 = 1
y increment = 8 / 10 = 0.8
slope = dy / dx = 0.8
```

| Step | Calculated x | Calculated y | Rounded x | Rounded y | Selected pixel |
|---:|---:|---:|---:|---:|---:|
| 0 | 20.000 | 10.000 | 20 | 10 | (20, 10) |
| 1 | 21.000 | 10.800 | 21 | 11 | (21, 11) |
| 2 | 22.000 | 11.600 | 22 | 12 | (22, 12) |
| 3 | 23.000 | 12.400 | 23 | 12 | (23, 12) |
| 4 | 24.000 | 13.200 | 24 | 13 | (24, 13) |
| 5 | 25.000 | 14.000 | 25 | 14 | (25, 14) |
| 6 | 26.000 | 14.800 | 26 | 15 | (26, 15) |
| 7 | 27.000 | 15.600 | 27 | 16 | (27, 16) |
| 8 | 28.000 | 16.400 | 28 | 16 | (28, 16) |
| 9 | 29.000 | 17.200 | 29 | 17 | (29, 17) |
| 10 | 30.000 | 18.000 | 30 | 18 | (30, 18) |

The manual sequence contains 11 pixels. The application compares each manual coordinate against the generated DDA coordinate; the captured output reports all 11 match.

## Screenshot evidence

![Task 6 manual DDA calculations and pixel-by-pixel match](evidence/task06-manual-validation.webp)

## Source and validation

- Manual comparison: [`src/task06.cpp`](../../src/task06.cpp)
- DDA generator: [`src/task01.cpp`](../../src/task01.cpp)
- Assignment-wide calculations: [`docs/validation.md`](../validation.md)
