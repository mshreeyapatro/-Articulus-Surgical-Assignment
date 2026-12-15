#include "../Common/CoordinateMapper.h"
#include "../Common/GeometryUtils.h"
#include "../Common/GridModel.h"
#include "../Problem1_CircleRasterization/CircleRasterizer.h"
#include "../Problem2_BestFitCircle/CircleFitter.h"
#include "../Problem2_BestFitCircle/EllipseFitter.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

using namespace Articulus;

namespace {

bool approxEqual(double a, double b, double tol = 1e-3) {
    return std::abs(a - b) <= tol;
}

void testGridModel() {
    GridModel grid(20, 20, 60.0);
    grid.updateLayout(800, 800);

    assert(grid.getPoints().size() == 400);
    assert(grid.getSelectedCount() == 0);

    const auto& pts = grid.getPoints();
    // Verify uniform spacing and centering
    const double spacing = grid.getSpacing();
    assert(spacing > 20.0);
    assert(approxEqual(pts[1].x - pts[0].x, spacing));
    assert(approxEqual(pts[20].y - pts[0].y, spacing));

    // Nearest point hit-testing
    const int nearIdx = grid.findNearestPoint(pts[42].x + 2.0, pts[42].y - 2.0, 0.45 * spacing);
    assert(nearIdx == 42);

    // Click far away from grid should return -1
    const int farIdx = grid.findNearestPoint(5.0, 5.0, 0.45 * spacing);
    assert(farIdx == -1);

    // Toggle and reset
    assert(grid.togglePoint(42) == true);
    assert(grid.getSelectedCount() == 1);
    assert(grid.togglePoint(42) == false);
    assert(grid.getSelectedCount() == 0);

    grid.setSelected(10, true);
    grid.setSelected(20, true);
    assert(grid.getSelectedCount() == 2);
    grid.resetSelection();
    assert(grid.getSelectedCount() == 0);

    std::cout << "[PASS] testGridModel\n";
}

void testCircleRasterizer() {
    GridModel grid(20, 20, 65.0);
    grid.updateLayout(800, 800);

    // Normal centered circle
    const double cx = 400.0;
    const double cy = 400.0;
    const double r = 150.0;
    const RasterizationResult res = CircleRasterizer::rasterize(grid, cx, cy, r);
    assert(!res.selectedIndices.empty());
    assert(res.hasInnerOuter);
    assert(res.innerRadius <= res.outerRadius);
    assert(res.innerRadius <= r + 0.5 * grid.getSpacing());
    assert(res.outerRadius >= r - 0.5 * grid.getSpacing());

    // Zero-radius edge case
    const RasterizationResult zeroRes = CircleRasterizer::rasterize(grid, cx, cy, 0.0);
    assert(zeroRes.selectedIndices.empty());
    assert(!zeroRes.hasInnerOuter);
    assert(grid.getSelectedCount() == 0);

    // Boundary circle (near corner)
    const RasterizationResult edgeRes = CircleRasterizer::rasterize(grid, 70.0, 70.0, 80.0);
    assert(!edgeRes.selectedIndices.empty());
    assert(edgeRes.hasInnerOuter);

    // Empty-selection tiny circle midway between grid points
    const auto& pts = grid.getPoints();
    const double midX = 0.5 * (pts[0].x + pts[1].x);
    const double midY = 0.5 * (pts[0].y + pts[20].y);
    const RasterizationResult emptyRes = CircleRasterizer::rasterize(grid, midX, midY, 1.0);
    assert(emptyRes.selectedIndices.empty());
    assert(!emptyRes.hasInnerOuter);

    std::cout << "[PASS] testCircleRasterizer\n";
}

void testCircleFitter() {
    // 1. Insufficient points (<3)
    assert(!CircleFitter::fit({}).valid);
    assert(!CircleFitter::fit({Point2D(100, 100)}).valid);
    assert(!CircleFitter::fit({Point2D(100, 100), Point2D(200, 200)}).valid);

    // 2. Repeated points
    assert(!CircleFitter::fit({Point2D(100, 100), Point2D(100, 100), Point2D(200, 200)}).valid);

    // 3. Collinear points
    assert(!CircleFitter::fit({Point2D(100, 100), Point2D(200, 200), Point2D(300, 300), Point2D(400, 400)}).valid);

    // 4. Non-finite input
    assert(!CircleFitter::fit({
        Point2D(std::numeric_limits<double>::quiet_NaN(), 100.0),
        Point2D(200.0, 100.0),
        Point2D(150.0, 200.0)
    }).valid);

    // 5. Exact circle recovery
    std::vector<Point2D> circlePts;
    const double trueCx = 385.0, trueCy = 415.0, trueR = 140.0;
    for (int i = 0; i < 12; ++i) {
        const double theta = (2.0 * GeometryUtils::kPi * i) / 12.0;
        circlePts.emplace_back(trueCx + trueR * std::cos(theta),
                               trueCy + trueR * std::sin(theta));
    }
    const CircleFitResult fitRes = CircleFitter::fit(circlePts);
    assert(fitRes.valid);
    assert(approxEqual(fitRes.centerX, trueCx, 1e-6));
    assert(approxEqual(fitRes.centerY, trueCy, 1e-6));
    assert(approxEqual(fitRes.radius, trueR, 1e-6));

    std::cout << "[PASS] testCircleFitter\n";
}

void testEllipseFitter() {
    // 1. Insufficient points (<5)
    assert(!EllipseFitter::fit({Point2D(0, 0), Point2D(1, 0), Point2D(0, 1), Point2D(1, 1)}).valid);

    // 2. Collinear points
    std::vector<Point2D> collinear;
    for (int i = 0; i < 6; ++i) {
        collinear.emplace_back(100.0 + i * 20.0, 100.0 + i * 20.0);
    }
    assert(!EllipseFitter::fit(collinear).valid);

    // 3. Rotated ellipse recovery
    const double trueCx = 410.0, trueCy = 390.0;
    const double trueA = 180.0, trueB = 90.0;
    const double trueAngle = 0.6; // radians
    const double cosA = std::cos(trueAngle);
    const double sinA = std::sin(trueAngle);

    std::vector<Point2D> ellipsePts;
    for (int i = 0; i < 16; ++i) {
        const double t = (2.0 * GeometryUtils::kPi * i) / 16.0;
        const double lx = trueA * std::cos(t);
        const double ly = trueB * std::sin(t);
        ellipsePts.emplace_back(trueCx + lx * cosA - ly * sinA,
                                trueCy + lx * sinA + ly * cosA);
    }

    const EllipseFitResult res = EllipseFitter::fit(ellipsePts);
    assert(res.valid);
    assert(approxEqual(res.centerX, trueCx, 1e-4));
    assert(approxEqual(res.centerY, trueCy, 1e-4));

    const double major = std::max(res.semiMajor, res.semiMinor);
    const double minor = std::min(res.semiMajor, res.semiMinor);
    assert(approxEqual(major, trueA, 1e-4));
    assert(approxEqual(minor, trueB, 1e-4));

    std::cout << "[PASS] testEllipseFitter\n";
}

} // namespace

int main() {
    testGridModel();
    testCircleRasterizer();
    testCircleFitter();
    testEllipseFitter();
    std::cout << "All algorithm unit tests passed!\n";
    return 0;
}

