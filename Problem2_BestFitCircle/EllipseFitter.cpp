#include "EllipseFitter.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace Articulus {

namespace {

bool invert3x3(const double m[3][3], double inv[3][3]) {
    const double a = m[0][0], b = m[0][1], c = m[0][2];
    const double d = m[1][0], e = m[1][1], f = m[1][2];
    const double g = m[2][0], h = m[2][1], i = m[2][2];

    const double c00 = e * i - f * h;
    const double c01 = -(d * i - f * g);
    const double c02 = d * h - e * g;
    const double c10 = -(b * i - c * h);
    const double c11 = a * i - c * g;
    const double c12 = -(a * h - b * g);
    const double c20 = b * f - c * e;
    const double c21 = -(a * f - c * d);
    const double c22 = a * e - b * d;

    const double det = a * c00 + b * c01 + c * c02;
    if (!GeometryUtils::isFinite(det) || std::abs(det) <= 1e-12) {
        return false;
    }

    const double invDet = 1.0 / det;
    inv[0][0] = c00 * invDet; inv[0][1] = c10 * invDet; inv[0][2] = c20 * invDet;
    inv[1][0] = c01 * invDet; inv[1][1] = c11 * invDet; inv[1][2] = c21 * invDet;
    inv[2][0] = c02 * invDet; inv[2][1] = c12 * invDet; inv[2][2] = c22 * invDet;
    return true;
}

std::vector<double> solveCubicRealRoots(double c2, double c1, double c0) {
    // Solve lambda^3 + c2*lambda^2 + c1*lambda + c0 = 0
    const double p = c1 - (c2 * c2) / 3.0;
    const double q = (2.0 * c2 * c2 * c2) / 27.0 - (c1 * c2) / 3.0 + c0;
    const double disc = (q * q) / 4.0 + (p * p * p) / 27.0;
    const double shift = -c2 / 3.0;

    std::vector<double> roots;
    if (disc > 1e-14) {
        const double sqrtDisc = std::sqrt(disc);
        const double u = std::cbrt(-0.5 * q + sqrtDisc);
        const double v = std::cbrt(-0.5 * q - sqrtDisc);
        roots.push_back(u + v + shift);
    } else if (disc < -1e-14) {
        const double r = std::sqrt(-p * p * p / 27.0);
        double cosArg = -0.5 * q / r;
        cosArg = std::max(-1.0, std::min(1.0, cosArg));
        const double phi = std::acos(cosArg);
        const double t = 2.0 * std::sqrt(-p / 3.0);
        roots.push_back(t * std::cos(phi / 3.0) + shift);
        roots.push_back(t * std::cos((phi + 2.0 * GeometryUtils::kPi) / 3.0) + shift);
        roots.push_back(t * std::cos((phi + 4.0 * GeometryUtils::kPi) / 3.0) + shift);
    } else {
        const double u = std::cbrt(-0.5 * q);
        roots.push_back(2.0 * u + shift);
        roots.push_back(-u + shift);
    }
    return roots;
}

std::array<double, 3> cross3(const std::array<double, 3>& a, const std::array<double, 3>& b) {
    return {
        a[1] * b[2] - a[2] * b[1],
        a[2] * b[0] - a[0] * b[2],
        a[0] * b[1] - a[1] * b[0]
    };
}

double normSq3(const std::array<double, 3>& v) {
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

std::array<double, 3> findNullVector(const double mat[3][3]) {
    const std::array<double, 3> r0 = {mat[0][0], mat[0][1], mat[0][2]};
    const std::array<double, 3> r1 = {mat[1][0], mat[1][1], mat[1][2]};
    const std::array<double, 3> r2 = {mat[2][0], mat[2][1], mat[2][2]};

    std::array<double, 3> c01 = cross3(r0, r1);
    std::array<double, 3> c02 = cross3(r0, r2);
    std::array<double, 3> c12 = cross3(r1, r2);

    std::array<double, 3> best = c01;
    double bestNorm = normSq3(c01);

    if (normSq3(c02) > bestNorm) {
        best = c02;
        bestNorm = normSq3(c02);
    }
    if (normSq3(c12) > bestNorm) {
        best = c12;
        bestNorm = normSq3(c12);
    }

    if (bestNorm > 1e-24) {
        const double invNorm = 1.0 / std::sqrt(bestNorm);
        best[0] *= invNorm;
        best[1] *= invNorm;
        best[2] *= invNorm;
    }
    return best;
}

} // namespace

EllipseFitResult EllipseFitter::fit(const std::vector<Point2D>& points) {
    EllipseFitResult result;

    // Deduplicate points
    std::vector<Point2D> uniquePts;
    uniquePts.reserve(points.size());
    for (const auto& pt : points) {
        if (!GeometryUtils::isFinite(pt.x) || !GeometryUtils::isFinite(pt.y)) {
            result.errorMessage = "Invalid non-finite point coordinates.";
            return result;
        }
        bool dup = false;
        for (const auto& u : uniquePts) {
            if (GeometryUtils::distanceSquared(pt.x, pt.y, u.x, u.y) <= 1e-6) {
                dup = true;
                break;
            }
        }
        if (!dup) {
            uniquePts.push_back(pt);
        }
    }

    if (uniquePts.size() < 5) {
        result.errorMessage = "Insufficient distinct points: at least 5 points required for an ellipse.";
        return result;
    }

    // Center and uniformly scale points for numerical conditioning
    double meanX = 0.0, meanY = 0.0;
    for (const auto& pt : uniquePts) {
        meanX += pt.x;
        meanY += pt.y;
    }
    const double n = static_cast<double>(uniquePts.size());
    meanX /= n;
    meanY /= n;

    double maxRadiusSq = 0.0;
    for (const auto& pt : uniquePts) {
        maxRadiusSq = std::max(maxRadiusSq, GeometryUtils::distanceSquared(pt.x, pt.y, meanX, meanY));
    }
    const double scale = std::sqrt(maxRadiusSq);
    if (scale <= GeometryUtils::kEpsilon) {
        result.errorMessage = "Degenerate point set: zero spatial spread.";
        return result;
    }

    // Build 6x6 scatter matrix S = D^T D partitioned into S1, S2, S3 (each 3x3)
    double S1[3][3] = {};
    double S2[3][3] = {};
    double S3[3][3] = {};

    for (const auto& pt : uniquePts) {
        const double u = (pt.x - meanX) / scale;
        const double v = (pt.y - meanY) / scale;

        const double d1[3] = {u * u, u * v, v * v};
        const double d2[3] = {u, v, 1.0};

        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                S1[r][c] += d1[r] * d1[c];
                S2[r][c] += d1[r] * d2[c];
                S3[r][c] += d2[r] * d2[c];
            }
        }
    }

    double S3Inv[3][3] = {};
    if (!invert3x3(S3, S3Inv)) {
        result.errorMessage = "Degenerate configuration: points are collinear or rank-deficient.";
        return result;
    }

    // T = -S3^-1 * S2^T
    double T[3][3] = {};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            double sum = 0.0;
            for (int k = 0; k < 3; ++k) {
                sum += S3Inv[r][k] * S2[c][k];
            }
            T[r][c] = -sum;
        }
    }

    // R = S1 + S2 * T
    double R[3][3] = {};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            double sum = S1[r][c];
            for (int k = 0; k < 3; ++k) {
                sum += S2[r][k] * T[k][c];
            }
            R[r][c] = sum;
        }
    }

    // M = C1^-1 * R, where C1^-1 = [[0, 0, 0.5], [0, -1, 0], [0.5, 0, 0]]
    double M[3][3] = {};
    for (int c = 0; c < 3; ++c) {
        M[0][c] = 0.5 * R[2][c];
        M[1][c] = -R[1][c];
        M[2][c] = 0.5 * R[0][c];
    }

    // Characteristic polynomial of M: lambda^3 + c2*lambda^2 + c1*lambda + c0 = 0
    const double trace = M[0][0] + M[1][1] + M[2][2];
    const double c2 = -trace;
    const double c1 =
        (M[0][0] * M[1][1] - M[0][1] * M[1][0]) +
        (M[0][0] * M[2][2] - M[0][2] * M[2][0]) +
        (M[1][1] * M[2][2] - M[1][2] * M[2][1]);
    const double detM =
        M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) -
        M[0][1] * (M[1][0] * M[2][2] - M[1][2] * M[2][0]) +
        M[0][2] * (M[1][0] * M[2][1] - M[1][1] * M[2][0]);
    const double c0 = -detM;

    const std::vector<double> eigenvalues = solveCubicRealRoots(c2, c1, c0);

    bool found = false;
    std::array<double, 3> bestA1 = {0.0, 0.0, 0.0};
    double bestError = 1e300;

    for (double lambda : eigenvalues) {
        double shifted[3][3] = {
            {M[0][0] - lambda, M[0][1],          M[0][2]},
            {M[1][0],          M[1][1] - lambda, M[1][2]},
            {M[2][0],          M[2][1],          M[2][2] - lambda}
        };
        const std::array<double, 3> cand = findNullVector(shifted);
        const double ellipseCond = 4.0 * cand[0] * cand[2] - cand[1] * cand[1];
        if (ellipseCond > 1e-10) {
            // Compute algebraic residual a1^T R a1
            double err = 0.0;
            for (int r = 0; r < 3; ++r) {
                for (int c = 0; c < 3; ++c) {
                    err += cand[r] * R[r][c] * cand[c];
                }
            }
            if (!found || err < bestError) {
                found = true;
                bestError = err;
                bestA1 = cand;
            }
        }
    }

    if (!found) {
        result.errorMessage = "Could not fit a valid ellipse to the selected points.";
        return result;
    }

    double A = bestA1[0];
    double B = bestA1[1];
    double C = bestA1[2];
    double D = T[0][0] * A + T[0][1] * B + T[0][2] * C;
    double E = T[1][0] * A + T[1][1] * B + T[1][2] * C;
    double F = T[2][0] * A + T[2][1] * B + T[2][2] * C;

    if (A < 0.0) {
        A = -A; B = -B; C = -C; D = -D; E = -E; F = -F;
    }

    const double delta = B * B - 4.0 * A * C;
    if (delta >= -1e-12) {
        result.errorMessage = "Fitted conic is not an ellipse (B^2 - 4AC >= 0).";
        return result;
    }

    const double u0 = (2.0 * C * D - B * E) / delta;
    const double v0 = (2.0 * A * E - B * D) / delta;
    const double theta = 0.5 * std::atan2(B, A - C);

    const double cosT = std::cos(theta);
    const double sinT = std::sin(theta);
    const double aPrime = A * cosT * cosT + B * sinT * cosT + C * sinT * sinT;
    const double cPrime = A * sinT * sinT - B * sinT * cosT + C * cosT * cosT;

    const double fCenter = A * u0 * u0 + B * u0 * v0 + C * v0 * v0 + D * u0 + E * v0 + F;
    const double rhs = -fCenter;

    if (aPrime <= 1e-12 || cPrime <= 1e-12 || rhs <= 1e-12) {
        result.errorMessage = "Degenerate ellipse: imaginary or zero semi-axes.";
        return result;
    }

    const double axisA = scale * std::sqrt(rhs / aPrime);
    const double axisB = scale * std::sqrt(rhs / cPrime);

    result.centerX = meanX + scale * u0;
    result.centerY = meanY + scale * v0;
    result.semiMajor = axisA;
    result.semiMinor = axisB;
    result.angleRad = theta;

    if (!GeometryUtils::isFinite(result.centerX) ||
        !GeometryUtils::isFinite(result.centerY) ||
        !GeometryUtils::isFinite(result.semiMajor) ||
        !GeometryUtils::isFinite(result.semiMinor) ||
        !GeometryUtils::isFinite(result.angleRad)) {
        result.errorMessage = "Numerical overflow in ellipse parameters.";
        return result;
    }

    result.valid = true;
    return result;
}

} // namespace Articulus

