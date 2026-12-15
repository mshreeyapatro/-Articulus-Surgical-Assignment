#ifndef ELLIPSE_FITTER_H
#define ELLIPSE_FITTER_H

#include "../Common/GeometryUtils.h"
#include <string>
#include <vector>

namespace Articulus {

/**
 * @brief Result of constrained least-squares ellipse fitting.
 */
struct EllipseFitResult {
    bool valid;
    double centerX;
    double centerY;
    double semiMajor;
    double semiMinor;
    double angleRad;
    std::string errorMessage;

    EllipseFitResult()
        : valid(false),
          centerX(0.0),
          centerY(0.0),
          semiMajor(0.0),
          semiMinor(0.0),
          angleRad(0.0) {}
};

/**
 * @brief Fits a 2D ellipse (Ax^2 + Bxy + Cy^2 + Dx + Ey + F = 0 with B^2 - 4AC < 0)
 * using Fitzgibbon's Direct Least-Squares method in pure C++.
 */
class EllipseFitter {
public:
    static EllipseFitResult fit(const std::vector<Point2D>& points);
};

} // namespace Articulus

#endif // ELLIPSE_FITTER_H

