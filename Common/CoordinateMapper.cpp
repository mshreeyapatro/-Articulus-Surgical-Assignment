#include "CoordinateMapper.h"
#include <algorithm>
#include <cmath>

namespace Articulus {

CoordinateMapper::CoordinateMapper(int rows, int cols, double margin)
    : m_rows(rows),
      m_cols(cols),
      m_margin(margin),
      m_canvasWidth(800),
      m_canvasHeight(800),
      m_startX(margin),
      m_startY(margin),
      m_spacingX(30.0),
      m_spacingY(30.0) {
    updateCanvasSize(m_canvasWidth, m_canvasHeight);
}

void CoordinateMapper::updateCanvasSize(int canvasWidth, int canvasHeight) {
    m_canvasWidth = std::max(1, canvasWidth);
    m_canvasHeight = std::max(1, canvasHeight);

    // Keep the grid square and centered inside the canvas with sufficient margins.
    const double minDim = static_cast<double>(std::min(m_canvasWidth, m_canvasHeight));
    const double usableSpan = std::max(20.0, minDim - 2.0 * m_margin);

    const int colIntervals = std::max(1, m_cols - 1);
    const int rowIntervals = std::max(1, m_rows - 1);

    const double uniformSpacing = usableSpan / static_cast<double>(std::max(colIntervals, rowIntervals));
    m_spacingX = uniformSpacing;
    m_spacingY = uniformSpacing;

    const double totalGridWidth = m_spacingX * static_cast<double>(colIntervals);
    const double totalGridHeight = m_spacingY * static_cast<double>(rowIntervals);

    m_startX = 0.5 * (static_cast<double>(m_canvasWidth) - totalGridWidth);
    m_startY = 0.5 * (static_cast<double>(m_canvasHeight) - totalGridHeight);
}

Point2D CoordinateMapper::gridToCanvas(int row, int col) const {
    const double x = m_startX + static_cast<double>(col) * m_spacingX;
    const double y = m_startY + static_cast<double>(row) * m_spacingY;
    return Point2D(x, y);
}

bool CoordinateMapper::canvasToNearestGrid(double x, double y, int& outRow, int& outCol,
                                           double selectionThreshold) const {
    if (m_rows <= 0 || m_cols <= 0 || m_spacingX <= 0.0 || m_spacingY <= 0.0) {
        return false;
    }

    const int approxCol = static_cast<int>(std::llround((x - m_startX) / m_spacingX));
    const int approxRow = static_cast<int>(std::llround((y - m_startY) / m_spacingY));

    if (approxCol < 0 || approxCol >= m_cols || approxRow < 0 || approxRow >= m_rows) {
        // Still check clamped boundary in case the click is just outside the outer border.
        const int clampedCol = std::max(0, std::min(m_cols - 1, approxCol));
        const int clampedRow = std::max(0, std::min(m_rows - 1, approxRow));
        const Point2D pt = gridToCanvas(clampedRow, clampedCol);
        if (GeometryUtils::distance(x, y, pt.x, pt.y) <= selectionThreshold) {
            outRow = clampedRow;
            outCol = clampedCol;
            return true;
        }
        return false;
    }

    const Point2D pt = gridToCanvas(approxRow, approxCol);
    if (GeometryUtils::distance(x, y, pt.x, pt.y) <= selectionThreshold) {
        outRow = approxRow;
        outCol = approxCol;
        return true;
    }
    return false;
}

} // namespace Articulus

