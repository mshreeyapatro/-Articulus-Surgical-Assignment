#include "MyCanvas.h"
#include "../Common/GeometryUtils.h"
#include <cmath>
#include <iostream>
#include <sstream>

namespace Articulus {

MyCanvas::MyCanvas(int width, int height)
    : Canvas(width, height, "Articulus - Problem 2: Best-Fit Circle (& Ellipse Extra Credit)"),
      m_grid(GridModel::kDefaultRows, GridModel::kDefaultCols, 65.0),
      m_showCircle(false),
      m_showEllipse(false),
      m_statusMessage("Click points to select, then press G (Circle), E (Ellipse), or C (Clear).") {
    m_grid.updateLayout(width, height);
}

void MyCanvas::clearAll() {
    m_grid.resetSelection();
    m_circleResult = CircleFitResult();
    m_ellipseResult = EllipseFitResult();
    m_showCircle = false;
    m_showEllipse = false;
    m_statusMessage = "Grid cleared. Click points to select.";
}

void MyCanvas::onReshape(int width, int height) {
    Canvas::onReshape(width, height);
    m_grid.updateLayout(width, height);

    // Recompute active fit if points are selected so resize stays accurate.
    if (m_showCircle) {
        m_circleResult = CircleFitter::fit(m_grid.getSelectedCoordinates());
        m_showCircle = m_circleResult.valid;
    }
    if (m_showEllipse) {
        m_ellipseResult = EllipseFitter::fit(m_grid.getSelectedCoordinates());
        m_showEllipse = m_ellipseResult.valid;
    }
}

void MyCanvas::onMouseButton(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
        return;
    }

    const double threshold = 0.45 * m_grid.getSpacing();
    const int idx = m_grid.findNearestPoint(static_cast<double>(x),
                                            static_cast<double>(y),
                                            threshold);
    if (idx >= 0) {
        m_grid.togglePoint(idx);
        std::ostringstream oss;
        oss << "Selected points: " << m_grid.getSelectedCount();
        m_statusMessage = oss.str();
        requestRedraw();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y) {
    if (key == 'g' || key == 'G') {
        const auto selected = m_grid.getSelectedCoordinates();
        m_circleResult = CircleFitter::fit(selected);
        m_showCircle = m_circleResult.valid;

        if (m_circleResult.valid) {
            std::ostringstream oss;
            oss << "Best-fit circle: center=(" << static_cast<int>(m_circleResult.centerX + 0.5)
                << ", " << static_cast<int>(m_circleResult.centerY + 0.5)
                << "), r=" << static_cast<int>(m_circleResult.radius + 0.5);
            m_statusMessage = oss.str();
        } else {
            m_statusMessage = m_circleResult.errorMessage;
            std::cerr << "[CircleFitter] " << m_circleResult.errorMessage << std::endl;
        }
        requestRedraw();
        return;
    }

    if (key == 'e' || key == 'E') {
        const auto selected = m_grid.getSelectedCoordinates();
        m_ellipseResult = EllipseFitter::fit(selected);
        m_showEllipse = m_ellipseResult.valid;

        if (m_ellipseResult.valid) {
            std::ostringstream oss;
            oss << "Best-fit ellipse: center=(" << static_cast<int>(m_ellipseResult.centerX + 0.5)
                << ", " << static_cast<int>(m_ellipseResult.centerY + 0.5)
                << "), a=" << static_cast<int>(m_ellipseResult.semiMajor + 0.5)
                << ", b=" << static_cast<int>(m_ellipseResult.semiMinor + 0.5);
            m_statusMessage = oss.str();
        } else {
            m_statusMessage = m_ellipseResult.errorMessage;
            std::cerr << "[EllipseFitter] " << m_ellipseResult.errorMessage << std::endl;
        }
        requestRedraw();
        return;
    }

    if (key == 'c' || key == 'C') {
        clearAll();
        requestRedraw();
        return;
    }

    Canvas::onKeyboard(key, x, y);
}

void MyCanvas::drawEllipse(float cx, float cy, float rx, float ry, float angleRad,
                           float r, float g, float b, int segments) const {
    if (rx <= 0.0f || ry <= 0.0f || segments < 3) {
        return;
    }

    const float cosA = std::cos(angleRad);
    const float sinA = std::sin(angleRad);
    const double step = (2.0 * GeometryUtils::kPi) / static_cast<double>(segments);

    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        const double t = step * static_cast<double>(i);
        const float lx = rx * static_cast<float>(std::cos(t));
        const float ly = ry * static_cast<float>(std::sin(t));
        const float wx = cx + lx * cosA - ly * sinA;
        const float wy = cy + lx * sinA + ly * cosA;
        glVertex2f(wx, wy);
    }
    glEnd();
}

void MyCanvas::onDisplay() {
    clearCanvas();

    // Render all 400 grid points (gray = unselected, blue = selected).
    for (const auto& pt : m_grid.getPoints()) {
        if (pt.selected) {
            drawPoint(static_cast<float>(pt.x), static_cast<float>(pt.y),
                      0.10f, 0.35f, 0.90f, 8.5f);
        } else {
            drawPoint(static_cast<float>(pt.x), static_cast<float>(pt.y),
                      0.55f, 0.55f, 0.55f, 6.0f);
        }
    }

    // Render fitted circle (thick blue) if valid.
    if (m_showCircle && m_circleResult.valid) {
        glLineWidth(2.5f);
        drawCircle(static_cast<float>(m_circleResult.centerX),
                   static_cast<float>(m_circleResult.centerY),
                   static_cast<float>(m_circleResult.radius),
                   0.10f, 0.35f, 0.90f, 96);
        glLineWidth(1.0f);
    }

    // Render fitted ellipse (Extra Credit, thick green) if valid.
    if (m_showEllipse && m_ellipseResult.valid) {
        glLineWidth(2.5f);
        drawEllipse(static_cast<float>(m_ellipseResult.centerX),
                    static_cast<float>(m_ellipseResult.centerY),
                    static_cast<float>(m_ellipseResult.semiMajor),
                    static_cast<float>(m_ellipseResult.semiMinor),
                    static_cast<float>(m_ellipseResult.angleRad),
                    0.10f, 0.65f, 0.25f, 96);
        glLineWidth(1.0f);
    }

    // Status overlays
    drawText(15.0f, static_cast<float>(getHeight() - 22),
             "Click: Toggle Point | G: Best-Fit Circle | E: Best-Fit Ellipse | C: Clear | ESC: Exit");
    drawText(15.0f, 16.0f, m_statusMessage, 0.15f, 0.15f, 0.55f);

    swapBuffers();
}

} // namespace Articulus

