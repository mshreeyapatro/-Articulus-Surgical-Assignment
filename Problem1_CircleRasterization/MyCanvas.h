#ifndef PROBLEM1_MY_CANVAS_H
#define PROBLEM1_MY_CANVAS_H

#include "../Common/Canvas.h"
#include "../Common/GridModel.h"
#include "CircleRasterizer.h"

namespace Articulus {

/**
 * @brief Application canvas for Problem 1: Circle Rasterization.
 *
 * Left mouse button down starts a new circle at the exact click coordinates,
 * dragging updates the preview radius continuously, and release rasterizes
 * the circle onto the 20x20 grid with inner and outer bounding circles.
 */
class MyCanvas : public Canvas {
public:
    MyCanvas(int width = 800, int height = 800);

protected:
    void onDisplay() override;
    void onReshape(int width, int height) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
    void onKeyboard(unsigned char key, int x, int y) override;

private:
    void resetAll();

    GridModel m_grid;
    bool m_isDragging;
    bool m_hasResult;
    double m_centerX;
    double m_centerY;
    double m_radius;
    RasterizationResult m_rasterResult;
};

} // namespace Articulus

#endif // PROBLEM1_MY_CANVAS_H

