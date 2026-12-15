#include "CircleRasterizer.h"
#include "../Common/GeometryUtils.h"
#include <algorithm>
#include <limits>

namespace Articulus {

RasterizationResult CircleRasterizer::rasterize(GridModel& grid,
                                                double centerX,
                                                double centerY,
                                                double radius) {
    RasterizationResult result;
    grid.resetSelection();

    if (!GeometryUtils::isFinite(centerX) ||
        !GeometryUtils::isFinite(centerY) ||
        !GeometryUtils::isFinite(radius) ||
        radius <= GeometryUtils::kEpsilon) {
        return result;
    }

    const double spacing = grid.getSpacing();
    if (spacing <= GeometryUtils::kEpsilon) {
        return result;
    }

    // Half-spacing radial tolerance forms a unit-width band around the circumference.
    const double tolerance = 0.5 * spacing;
    const auto& points = grid.getPoints();

    double minDist = std::numeric_limits<double>::max();
    double maxDist = 0.0;

    for (size_t i = 0; i < points.size(); ++i) {
        const double d = GeometryUtils::distance(centerX, centerY, points[i].x, points[i].y);
        const double radialError = std::abs(d - radius);

        if (radialError <= tolerance) {
            const int idx = static_cast<int>(i);
            grid.setSelected(idx, true);
            result.selectedIndices.push_back(idx);
            minDist = std::min(minDist, d);
            maxDist = std::max(maxDist, d);
        }
    }

    if (!result.selectedIndices.empty()) {
        result.hasInnerOuter = true;
        result.innerRadius = minDist;
        result.outerRadius = maxDist;
    }

    return result;
}

} // namespace Articulus

