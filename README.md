# Articulus - Software Engineer (C++) Assignment

**Candidate:** M Shreeya Patro  
**Environment:** Windows 11 | Visual Studio 2022 (`v143`, C++17) / MSYS2 UCRT64 `g++` | OpenGL / FreeGLUT

## Overview
This repository implements the two mandatory C++/OpenGL/GLUT problems and the optional extra-credit task:
1. **Problem 1 - Circle Rasterization**: Interactive mouse-dragged circle rasterized onto a $20 \times 20$ grid with a thick blue original circle, highlighted blue grid points, and thin red inner/outer bounding circles.
2. **Problem 2 - Best-Fit Circle (+ Extra Credit Best-Fit Ellipse)**: Interactive point selection on a $20 \times 20$ grid with algebraic least-squares circle fitting (`G`), constrained direct least-squares ellipse fitting (`E`), and grid reset (`C`).

## Project Structure
```text
Articulus/
├── ArticulusAssignment.sln         # Visual Studio solution (Problem 1 & Problem 2)
├── build.ps1                       # Automated MSYS2 g++ build script
├── README.md
├── Common/
│   ├── Canvas.h / .cpp             # Base OpenGL/GLUT window & callback wrapper (with glutMotionFunc)
│   ├── CoordinateMapper.h / .cpp   # Grid <-> Canvas coordinate conversion
│   ├── GeometryUtils.h             # Distance, angle, and numerical helpers
│   └── GridModel.h / .cpp          # 20x20 (400-point) grid state and O(400) nearest-point lookup
├── Problem1_CircleRasterization/
│   ├── Problem1_CircleRasterization.vcxproj / .filters
│   ├── main.cpp
│   ├── MyCanvas.h / .cpp           # Drag interaction, preview, and rendering
│   └── CircleRasterizer.h / .cpp   # Radial-error band rasterizer and inner/outer radii
├── Problem2_BestFitCircle/
│   ├── Problem2_BestFitCircle.vcxproj / .filters
│   ├── main.cpp
│   ├── MyCanvas.h / .cpp           # Click toggle, keyboard controls, and rendering
│   ├── CircleFitter.h / .cpp       # Centroid-shifted least squares + 3x3 Gaussian elimination
│   └── EllipseFitter.h / .cpp      # Fitzgibbon direct least-squares ellipse fitter (Extra Credit)
├── tests/
│   └── AlgorithmTests.cpp          # Automated unit tests for GridModel, Rasterizer, CircleFitter, EllipseFitter
└── Documentation/
    ├── Algorithm_Explanation.md
    ├── Testing_Report.md
    └── Screenshots/
```

## Build & Run Instructions

### Option A: Visual Studio (2022 / `v143`)
1. Ensure `glut.h`, `glut32.lib` (matching Win32 or x64), and `glut32.dll` are available in your Visual Studio include/library/output paths.
2. Open [ArticulusAssignment.sln](file:///c:/Professional/Nxtwave%20placement%20projects/Articulus/ArticulusAssignment.sln).
3. Select **Debug** or **Release** (`Win32` or `x64`), then build and run either `Problem1_CircleRasterization` or `Problem2_BestFitCircle`.

### Option B: Windows / MSYS2 UCRT64 (`g++` + FreeGLUT)
#### Prerequisites
- `g++` (C++17) from MSYS2 UCRT64 (`C:\msys64\ucrt64\bin`)
- `freeglut` (`mingw-w64-ucrt-x86_64-freeglut`), `opengl32`, `glu32`

#### Build & Run
```powershell
.\build.ps1
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
.\build\Problem1_CircleRasterization.exe
.\build\Problem2_BestFitCircle.exe
.\build\AlgorithmTests.exe
```

## Controls
### Problem 1 - Circle Rasterization
- **Left Mouse Drag**: Set exact center at mouse-down (no grid snapping), preview radius while dragging, and rasterize on release.
- **`C`**: Clear current circle and reset all grid points to gray.
- **`ESC`**: Exit.

### Problem 2 - Best-Fit Circle & Extra Credit Ellipse
- **Left Mouse Click**: Toggle nearest grid point within threshold (Gray <-> Blue).
- **`G`**: Compute and draw the best-fit circle (thick blue).
- **`E`**: Compute and draw the best-fit ellipse (Extra Credit, thick green).
- **`C`**: Reset all grid points to gray and clear fitted shapes.
- **`ESC`**: Exit.

## Algorithm Summary
- **Problem 1 (`CircleRasterizer`)**: Computes radial error $e = |d - r|$ for all 400 grid points and selects points within $e \le 0.5 \cdot \text{spacing}$. Inner and outer radii are $r_{\text{inner}} = \min(d_i)$ and $r_{\text{outer}} = \max(d_i)$ over selected points.
- **Problem 2 (`CircleFitter`)**: Uses centroid-shifted algebraic least squares ($u^2 + v^2 + Au + Bv + C = 0$) solved via $3 \times 3$ Gaussian elimination with partial pivoting, rejecting $< 3$ distinct points, duplicates, and collinear configurations.
- **Extra Credit (`EllipseFitter`)**: Implements Fitzgibbon's direct least-squares conic fit ($B^2 - 4AC < 0$) in pure C++ with analytic cubic eigenvalue solving and rotated `GL_LINE_LOOP` rendering.

See [Algorithm_Explanation.md](file:///c:/Professional/Nxtwave%20placement%20projects/Articulus/Documentation/Algorithm_Explanation.md) for full derivations.

## Known Limitations
- **Small / Off-Grid Circles in Problem 1**: A circle with radius much smaller than $0.5 \cdot \text{spacing}$ centered midway between grid points may yield an empty selection (handled safely without inner/outer circles).
- **Algebraic vs. Geometric Fit**: `CircleFitter` minimizes algebraic residual rather than Euclidean geometric distance; for tightly clustered arcs with noise, algebraic fit can slightly underestimate radius compared to iterative geometric fitting.
- **Ellipse Fitting Minimum Points**: `EllipseFitter` requires at least 5 distinct non-collinear points.
