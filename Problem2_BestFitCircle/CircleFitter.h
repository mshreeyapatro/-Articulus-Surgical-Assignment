#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H

#include "../Common/GeometryUtils.h"
#include <string>
#include <vector>

namespace Articulus {

/**
 * @brief Result of least-squares circle fitting.
 */
struct CircleFitResult {
    bool valid;
    double centerX;
    double centerY;
    double radius;
    std::string errorMessage;

    CircleFitResult()
        : valid(false), centerX(0.0), centerY(0.0), radius(0.0) {}
};

/**
 * @brief Fits a 2D circle to N selected points using Algebraic Least Squares
 * (centroid-shifted for numerical stability) solved via 3x3 Gaussian elimination
 * with partial pivoting.
 */
class CircleFitter {
public:
    static CircleFitResult fit(const std::vector<Point2D>& points);
};

} // namespace Articulus

#endif // CIRCLE_FITTER_H

