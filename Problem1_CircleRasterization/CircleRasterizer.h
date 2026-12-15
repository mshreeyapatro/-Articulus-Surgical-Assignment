#ifndef CIRCLE_RASTERIZER_H
#define CIRCLE_RASTERIZER_H

#include "../Common/GridModel.h"
#include <vector>

namespace Articulus {

/**
 * @brief Holds the output of Problem 1 circle rasterization.
 */
struct RasterizationResult {
    std::vector<int> selectedIndices;
    bool hasInnerOuter;
    double innerRadius;
    double outerRadius;

    RasterizationResult()
        : hasInnerOuter(false), innerRadius(0.0), outerRadius(0.0) {}
};

/**
 * @brief Rasterizes a continuous circle onto a 20x20 grid and computes
 * inner/outer bounding circle radii from the selected grid points.
 *
 * Strategy:
 *  - Computes radial error e = |d - r| for each grid point, where d is the
 *    Euclidean distance from the exact circle center.
 *  - Selects all grid points with e <= 0.5 * gridSpacing. This distance-band
 *    criterion guarantees a connected circumference representation without
 *    filling the interior.
 *  - Computes r_inner = min(d_i) and r_outer = max(d_i) over selected points,
 *    safely handling empty selections and zero-radius inputs.
 */
class CircleRasterizer {
public:
    static RasterizationResult rasterize(GridModel& grid, double centerX, double centerY, double radius);
};

} // namespace Articulus

#endif // CIRCLE_RASTERIZER_H

