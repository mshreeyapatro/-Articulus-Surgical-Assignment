#ifndef PROBLEM2_MY_CANVAS_H
#define PROBLEM2_MY_CANVAS_H

#include "../Common/Canvas.h"
#include "../Common/GridModel.h"
#include "CircleFitter.h"
#include "EllipseFitter.h"
#include <string>

namespace Articulus {

/**
 * @brief Application canvas for Problem 2: Best-Fit Circle (+ Extra Credit Best-Fit Ellipse).
 *
 * Controls:
 *  - Left Click: Toggle nearest grid point (Gray <-> Blue)
 *  - G: Calculate & display best-fit circle (thick blue)
 *  - E: Calculate & display best-fit ellipse (Extra Credit, thick green)
 *  - C: Clear all selected points and fitted shapes
 *  - ESC: Exit
 */
class MyCanvas : public Canvas {
public:
    MyCanvas(int width = 800, int height = 800);

protected:
    void onDisplay() override;
    void onReshape(int width, int height) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onKeyboard(unsigned char key, int x, int y) override;

private:
    void drawEllipse(float cx, float cy, float rx, float ry, float angleRad,
                     float r, float g, float b, int segments = 96) const;
    void clearAll();

    GridModel m_grid;
    CircleFitResult m_circleResult;
    EllipseFitResult m_ellipseResult;
    bool m_showCircle;
    bool m_showEllipse;
    std::string m_statusMessage;
};

} // namespace Articulus

#endif // PROBLEM2_MY_CANVAS_H

