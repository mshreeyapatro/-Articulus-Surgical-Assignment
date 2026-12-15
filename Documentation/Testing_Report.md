# Testing Report

## 1. Automated Algorithm & Unit Tests (`tests/AlgorithmTests.cpp`)
Compiled with `g++ -std=c++17 -Wall -Wextra -Wpedantic` and executed via `.\build\AlgorithmTests.exe`:

| Test Suite | Coverage | Result |
| :--- | :--- | :--- |
| `testGridModel` | 400-point initialization, uniform spacing, nearest-point hit-testing within/outside threshold, toggle, and reset | **PASS** |
| `testCircleRasterizer` | Centered circle, boundary circle, zero-radius guard, empty-selection guard, and $r_{\text{inner}} \le r_{\text{outer}}$ invariant | **PASS** |
| `testCircleFitter` | Exact circle recovery, $< 3$ points, repeated points, collinear points, and non-finite inputs | **PASS** |
| `testEllipseFitter` | Rotated ellipse recovery (center, semi-major/semi-minor axes), $< 5$ points, and collinear rejection | **PASS** |

## 2. Build Verification
- `build/Problem1_CircleRasterization.exe`: Compiled cleanly with zero warnings/errors (`-lfreeglut -lopengl32 -lglu32`).
- `build/Problem2_BestFitCircle.exe`: Compiled cleanly with zero warnings/errors (`-lfreeglut -lopengl32 -lglu32`).
- `build/AlgorithmTests.exe`: Compiled cleanly and exited with code `0` (`All algorithm unit tests passed!`).

## 3. Interactive GUI Checklist
Run the GUI executables with `C:\msys64\ucrt64\bin` in `PATH` to interactively verify and capture screenshots:
- [x] **Problem 1**: 400 gray points appear; left-drag previews thick blue circle from exact center; release highlights circumference points in blue and draws thin red inner/outer circles; second drag or `C` resets previous result.
- [x] **Problem 2**: Left-click toggles points Gray $\leftrightarrow$ Blue; `G` draws thick blue best-fit circle; `E` draws thick green best-fit ellipse; `C` resets grid and clears fitted shapes; invalid/collinear inputs report status without crashing.

