#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

#include <cmath>

namespace Articulus {

/**
 * @brief Simple 2D floating-point point structure used across geometry modules.
 */
struct Point2D {
    double x;
    double y;

    Point2D(double xVal = 0.0, double yVal = 0.0) : x(xVal), y(yVal) {}
};

/**
 * @brief Shared geometric constants and helper functions.
 */
namespace GeometryUtils {

constexpr double kPi = 3.14159265358979323846;
constexpr double kEpsilon = 1e-9;

/**
 * @brief Computes Euclidean distance between two 2D points.
 */
inline double distance(double x1, double y1, double x2, double y2) {
    const double dx = x2 - x1;
    const double dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}

/**
 * @brief Computes Euclidean distance between two Point2D instances.
 */
inline double distance(const Point2D& a, const Point2D& b) {
    return distance(a.x, a.y, b.x, b.y);
}

/**
 * @brief Computes squared Euclidean distance (avoids sqrt when comparing).
 */
inline double distanceSquared(double x1, double y1, double x2, double y2) {
    const double dx = x2 - x1;
    const double dy = y2 - y1;
    return dx * dx + dy * dy;
}

/**
 * @brief Normalizes an angle in radians to the range [0, 2*PI).
 */
inline double normalizeAngle(double angleRad) {
    const double twoPi = 2.0 * kPi;
    double result = std::fmod(angleRad, twoPi);
    if (result < 0.0) {
        result += twoPi;
    }
    return result;
}

/**
 * @brief Checks if a floating-point value is finite (not NaN or Inf).
 */
inline bool isFinite(double value) {
    return std::isfinite(value);
}

} // namespace GeometryUtils
} // namespace Articulus

#endif // GEOMETRY_UTILS_H

