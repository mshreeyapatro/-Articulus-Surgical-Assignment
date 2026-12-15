#ifndef COORDINATE_MAPPER_H
#define COORDINATE_MAPPER_H

#include "GeometryUtils.h"

namespace Articulus {

/**
 * @brief Converts between logical (row, col) grid coordinates and canvas pixel coordinates.
 *
 * Keeps grid geometry centralized so resizing the canvas or changing margins
 * updates all coordinate conversions consistently.
 */
class CoordinateMapper {
public:
    CoordinateMapper(int rows = 20, int cols = 20, double margin = 60.0);

    /**
     * @brief Recomputes grid origin and spacing for a given canvas size.
     */
    void updateCanvasSize(int canvasWidth, int canvasHeight);

    /**
     * @brief Converts logical (row, col) to canvas (x, y) pixel coordinates.
     */
    Point2D gridToCanvas(int row, int col) const;

    /**
     * @brief Converts canvas (x, y) to the nearest logical (row, col) indices.
     * @return true if the canvas point lies within selectionThreshold of the nearest grid point.
     */
    bool canvasToNearestGrid(double x, double y, int& outRow, int& outCol,
                             double selectionThreshold) const;

    int getRows() const { return m_rows; }
    int getCols() const { return m_cols; }
    double getStartX() const { return m_startX; }
    double getStartY() const { return m_startY; }
    double getSpacingX() const { return m_spacingX; }
    double getSpacingY() const { return m_spacingY; }
    double getAverageSpacing() const { return 0.5 * (m_spacingX + m_spacingY); }

private:
    int m_rows;
    int m_cols;
    double m_margin;
    int m_canvasWidth;
    int m_canvasHeight;
    double m_startX;
    double m_startY;
    double m_spacingX;
    double m_spacingY;
};

} // namespace Articulus

#endif // COORDINATE_MAPPER_H

