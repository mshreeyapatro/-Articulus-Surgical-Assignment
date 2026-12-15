# Algorithm Explanation

## 1. Shared Foundation (`Common/`)
- **Grid Generation ($O(400)$)**: `GridModel` initializes $20 \times 20 = 400$ `GridPoint` entries. `CoordinateMapper::updateCanvasSize()` computes uniform spacing from the smaller canvas dimension minus margins (`65 px`), centering the square grid within the window.
- **Coordinate Separation**: Logical `(row, col)` indices are mapped to floating-point canvas coordinates `(x, y)`. GLUT's top-left mouse `y` coordinate is converted to OpenGL's bottom-left origin via `canvasY = height - y` inside `Canvas`.
- **Nearest-Point Selection ($O(400)$)**: `GridModel::findNearestPoint()` scans all 400 points using squared Euclidean distance and accepts a click only if `distance <= 0.45 * spacing`.

## 2. Problem 1 – Circle Rasterization (`CircleRasterizer`)
1. **Exact Center & Radius**: Mouse-down records exact floating-point `(centerX, centerY)` without snapping to the grid. During `glutMotionFunc`, radius is updated as:
   $$r = \sqrt{(x_2 - x_1)^2 + (y_2 - y_1)^2}$$
2. **Circumference Point Selection ($O(400)$)**: For each grid point $p_i$, we compute $d_i = \|p_i - c\|_2$ and radial error $e_i = |d_i - r|$. Points satisfying:
   $$e_i \le 0.5 \cdot s$$
   (where $s$ is the grid spacing) are selected and highlighted in blue. This unit-width radial band ensures a clean, connected ring without filling the interior.
3. **Inner and Outer Bounding Circles ($O(k)$)**: Over the $k$ selected grid points, we compute:
   $$r_{\text{inner}} = \min_i(d_i), \qquad r_{\text{outer}} = \max_i(d_i)$$
   Both are drawn in thin red (`glLineWidth(1.0f)`) around the original center, while the original circle is drawn in thick blue (`glLineWidth(3.0f)`). Zero-radius drags and empty selections are guarded safely.

## 3. Problem 2 – Best-Fit Circle (`CircleFitter`)
1. **Centroid-Shifted Algebraic Least Squares**: To avoid catastrophic cancellation at pixel coordinates ($10^2$–$10^3$), selected points are shifted to their centroid $(\bar{x}, \bar{y})$:
   $$u_i = x_i - \bar{x}, \qquad v_i = y_i - \bar{y}$$
   We fit $u^2 + v^2 + Au + Bv + C = 0$ by minimizing $\sum (u_i^2 + v_i^2 + Au_i + Bv_i + C)^2$, yielding the $3 \times 3$ normal equations:
   $$\begin{bmatrix} \sum u_i^2 & \sum u_i v_i & \sum u_i \\ \sum u_i v_i & \sum v_i^2 & \sum v_i \\ \sum u_i & \sum v_i & n \end{bmatrix} \begin{bmatrix} A \\ B \\ C \end{bmatrix} = -\begin{bmatrix} \sum u_i(u_i^2 + v_i^2) \\ \sum v_i(u_i^2 + v_i^2) \\ \sum (u_i^2 + v_i^2) \end{bmatrix}$$
2. **Gaussian Elimination with Partial Pivoting ($O(1)$)**: The $3 \times 3$ system is solved with row partial pivoting. Pivots below $10^{-9} \cdot \|M\|_\infty$ are rejected to catch collinear and nearly collinear point sets.
3. **Parameter Recovery & Validation**:
   $$a = \bar{x} - \frac{A}{2}, \qquad b = \bar{y} - \frac{B}{2}, \qquad r = \sqrt{\frac{A^2 + B^2}{4} - C}$$
   Inputs with $< 3$ distinct points, duplicate points, collinear points, non-positive $r^2$, or non-finite values return a descriptive error without crashing.

## 4. Extra Credit – Best-Fit Ellipse (`EllipseFitter`)
`EllipseFitter` implements **Fitzgibbon's Direct Least-Squares Ellipse Fitting** in pure C++ with no external linear algebra libraries:
- Points are centered and uniformly scaled for conditioning.
- The $6 \times 6$ scatter matrix $S = D^T D$ is reduced via Schur complement $R = S_1 - S_2 S_3^{-1} S_2^T$ to a $3 \times 3$ eigensystem $M = C_1^{-1} R$.
- Real eigenvalues of $M$ are found analytically via the cubic characteristic polynomial, and the nullspace vector satisfying $4AC - B^2 > 0$ yields the conic $Ax^2 + Bxy + Cy^2 + Dx + Ey + F = 0$.
- The conic is decomposed into center $(x_0, y_0)$, rotation $\theta = \frac{1}{2}\operatorname{atan2}(B, A - C)$, and semi-axes $(a, b)$, then rendered as a rotated 96-segment `GL_LINE_LOOP`.

