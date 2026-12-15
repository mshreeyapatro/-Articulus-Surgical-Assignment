#include "GridModel.h"
#include <limits>

namespace Articulus {

GridModel::GridModel(int rows, int cols, double margin)
    : m_rows(rows),
      m_cols(cols),
      m_mapper(rows, cols, margin) {
    m_points.reserve(static_cast<size_t>(m_rows * m_cols));
    for (int r = 0; r < m_rows; ++r) {
        for (int c = 0; c < m_cols; ++c) {
            const Point2D pos = m_mapper.gridToCanvas(r, c);
            m_points.emplace_back(r, c, pos.x, pos.y, false);
        }
    }
}

void GridModel::updateLayout(int canvasWidth, int canvasHeight) {
    m_mapper.updateCanvasSize(canvasWidth, canvasHeight);
    rebuildCoordinates();
}

void GridModel::rebuildCoordinates() {
    for (auto& pt : m_points) {
        const Point2D pos = m_mapper.gridToCanvas(pt.row, pt.col);
        pt.x = pos.x;
        pt.y = pos.y;
    }
}

void GridModel::resetSelection() {
    for (auto& pt : m_points) {
        pt.selected = false;
    }
}

void GridModel::setSelected(int index, bool selected) {
    if (index >= 0 && index < static_cast<int>(m_points.size())) {
        m_points[static_cast<size_t>(index)].selected = selected;
    }
}

bool GridModel::togglePoint(int index) {
    if (index < 0 || index >= static_cast<int>(m_points.size())) {
        return false;
    }
    auto& pt = m_points[static_cast<size_t>(index)];
    pt.selected = !pt.selected;
    return pt.selected;
}

int GridModel::findNearestPoint(double mouseX, double mouseY, double maxDistance) const {
    if (maxDistance < 0.0) {
        return -1;
    }

    const double maxDistSq = maxDistance * maxDistance;
    double bestDistSq = std::numeric_limits<double>::max();
    int bestIndex = -1;

    for (size_t i = 0; i < m_points.size(); ++i) {
        const double dSq = GeometryUtils::distanceSquared(
            mouseX, mouseY, m_points[i].x, m_points[i].y);
        if (dSq <= maxDistSq && dSq < bestDistSq) {
            bestDistSq = dSq;
            bestIndex = static_cast<int>(i);
        }
    }
    return bestIndex;
}

std::vector<Point2D> GridModel::getSelectedCoordinates() const {
    std::vector<Point2D> selected;
    selected.reserve(m_points.size());
    for (const auto& pt : m_points) {
        if (pt.selected) {
            selected.emplace_back(pt.x, pt.y);
        }
    }
    return selected;
}

int GridModel::getSelectedCount() const {
    int count = 0;
    for (const auto& pt : m_points) {
        if (pt.selected) {
            ++count;
        }
    }
    return count;
}

} // namespace Articulus

