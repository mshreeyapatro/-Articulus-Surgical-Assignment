#include "CircleFitter.h"
#include <algorithm>
#include <cmath>

namespace Articulus {

namespace {

bool solveLinear3x3(double mat[3][4], double out[3]) {
    double maxEntry = 0.0;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            maxEntry = std::max(maxEntry, std::abs(mat[r][c]));
        }
    }
    if (maxEntry <= GeometryUtils::kEpsilon) {
        return false;
    }

    const double pivotTol = 1e-9 * maxEntry;

    for (int col = 0; col < 3; ++col) {
        // Partial pivoting: choose row with largest absolute value in current column.
        int pivotRow = col;
        double bestVal = std::abs(mat[col][col]);
        for (int r = col + 1; r < 3; ++r) {
            const double val = std::abs(mat[r][col]);
            if (val > bestVal) {
                bestVal = val;
                pivotRow = r;
            }
        }

        if (bestVal <= pivotTol || !GeometryUtils::isFinite(bestVal)) {
            return false; // Singular or nearly collinear system.
        }

        if (pivotRow != col) {
            for (int c = col; c < 4; ++c) {
                std::swap(mat[col][c], mat[pivotRow][c]);
            }
        }

        const double pivot = mat[col][col];
        for (int r = col + 1; r < 3; ++r) {
            const double factor = mat[r][col] / pivot;
            mat[r][col] = 0.0;
            for (int c = col + 1; c < 4; ++c) {
                mat[r][c] -= factor * mat[col][c];
            }
        }
    }

    // Back-substitution
    for (int r = 2; r >= 0; --r) {
        double sum = mat[r][3];
        for (int c = r + 1; c < 3; ++c) {
            sum -= mat[r][c] * out[c];
        }
        out[r] = sum / mat[r][r];
        if (!GeometryUtils::isFinite(out[r])) {
            return false;
        }
    }
    return true;
}

} // namespace

CircleFitResult CircleFitter::fit(const std::vector<Point2D>& points) {
    CircleFitResult result;

    if (points.size() < 3) {
        result.errorMessage = "Insufficient points: select at least 3 non-collinear points.";
        return result;
    }

    // Filter / count distinct points to guard against repeated points.
    std::vector<Point2D> uniquePts;
    uniquePts.reserve(points.size());
    for (const auto& pt : points) {
        if (!GeometryUtils::isFinite(pt.x) || !GeometryUtils::isFinite(pt.y)) {
            result.errorMessage = "Invalid non-finite point coordinates.";
            return result;
        }
        bool duplicate = false;
        for (const auto& u : uniquePts) {
            if (GeometryUtils::distanceSquared(pt.x, pt.y, u.x, u.y) <= 1e-6) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            uniquePts.push_back(pt);
        }
    }

    if (uniquePts.size() < 3) {
        result.errorMessage = "Insufficient distinct points: at least 3 unique points required.";
        return result;
    }

    // Shift to centroid for numerical conditioning.
    double meanX = 0.0;
    double meanY = 0.0;
    for (const auto& pt : uniquePts) {
        meanX += pt.x;
        meanY += pt.y;
    }
    const double n = static_cast<double>(uniquePts.size());
    meanX /= n;
    meanY /= n;

    double suu = 0.0, suv = 0.0, svv = 0.0;
    double su = 0.0, sv = 0.0;
    double suzz = 0.0, svzz = 0.0, szz = 0.0;

    for (const auto& pt : uniquePts) {
        const double u = pt.x - meanX;
        const double v = pt.y - meanY;
        const double zz = u * u + v * v;

        suu += u * u;
        suv += u * v;
        svv += v * v;
        su += u;
        sv += v;
        suzz += u * zz;
        svzz += v * zz;
        szz += zz;
    }

    // Normal equations: M * [A, B, C]^T = rhs
    double aug[3][4] = {
        {suu, suv, su, -suzz},
        {suv, svv, sv, -svzz},
        {su,  sv,  n,  -szz}
    };

    double coeffs[3] = {0.0, 0.0, 0.0};
    if (!solveLinear3x3(aug, coeffs)) {
        result.errorMessage = "Degenerate configuration: selected points are collinear or nearly collinear.";
        return result;
    }

    const double A = coeffs[0];
    const double B = coeffs[1];
    const double C = coeffs[2];

    const double localCx = -0.5 * A;
    const double localCy = -0.5 * B;
    const double radiusSq = (A * A + B * B) * 0.25 - C;

    if (!GeometryUtils::isFinite(radiusSq) || radiusSq <= GeometryUtils::kEpsilon) {
        result.errorMessage = "Invalid fit: computed radius squared is non-positive.";
        return result;
    }

    result.centerX = meanX + localCx;
    result.centerY = meanY + localCy;
    result.radius = std::sqrt(radiusSq);

    if (!GeometryUtils::isFinite(result.centerX) ||
        !GeometryUtils::isFinite(result.centerY) ||
        !GeometryUtils::isFinite(result.radius)) {
        result.errorMessage = "Numerical overflow while computing circle parameters.";
        return result;
    }

    result.valid = true;
    return result;
}

} // namespace Articulus

