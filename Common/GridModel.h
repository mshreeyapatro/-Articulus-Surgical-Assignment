#ifndef GRID_MODEL_H
#define GRID_MODEL_H

#include "CoordinateMapper.h"
#include "GeometryUtils.h"
#include <vector>

namespace Articulus {

/**
 * @brief Represents a single point on the 20x20 grid.
 */
struct GridPoint {
    int row;
    int col;
    double x;
    double y;
    bool selected;

    GridPoint(int r = 0, int c = 0, double px = 0.0, double py = 0.0, bool sel = false)
        : row(r), col(c), x(px), y(py), selected(sel) {}
};

/**
 * @brief Manages the 20x20 (400-point) grid, its layout, and point selection states.
 */
class GridModel {
public:
    static constexpr int kDefaultRows = 20;
    static constexpr int kDefaultCols = 20;

    GridModel(int rows = kDefaultRows, int cols = kDefaultCols, double margin = 60.0);

    /**
     * @brief Updates canvas dimensions and recalculates all grid point coordinates.
     * Selection state is preserved across resizes.
     */
    void updateLayout(int canvasWidth, int canvasHeight);

    /**
     * @brief Resets all grid points to unselected (gray).
     */
    void resetSelection();

    /**
     * @brief Sets the selection state of a grid point by flat index.
     */
    void setSelected(int index, bool selected);

    /**
     * @brief Toggles the selection state of a grid point by flat index.
     * @return New selection state, or false if index is out of range.
     */
    bool togglePoint(int index);

    /**
     * @brief Finds the nearest grid point to (mouseX, mouseY) within threshold.
     * Performs an O(N) linear scan over all 400 grid points.
     * @return Flat index in [0, N-1], or -1 if no point is within maxDistance.
     */
    int findNearestPoint(double mouseX, double mouseY, double maxDistance) const;

    /**
     * @brief Returns canvas coordinates of all currently selected points.
     */
    std::vector<Point2D> getSelectedCoordinates() const;

    /**
     * @brief Returns the count of currently selected points.
     */
    int getSelectedCount() const;

    const std::vector<GridPoint>& getPoints() const { return m_points; }
    int getRows() const { return m_rows; }
    int getCols() const { return m_cols; }
    double getSpacing() const { return m_mapper.getAverageSpacing(); }
    const CoordinateMapper& getMapper() const { return m_mapper; }

private:
    void rebuildCoordinates();

    int m_rows;
    int m_cols;
    CoordinateMapper m_mapper;
    std::vector<GridPoint> m_points;
};

} // namespace Articulus

#endif // GRID_MODEL_H

