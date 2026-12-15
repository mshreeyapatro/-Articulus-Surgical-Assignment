#include "MyCanvas.h"
#include "../Common/GeometryUtils.h"
#include <sstream>

namespace Articulus {

MyCanvas::MyCanvas(int width, int height)
    : Canvas(width, height, "Articulus - Problem 1: Circle Rasterization"),
      m_grid(GridModel::kDefaultRows, GridModel::kDefaultCols, 65.0),
      m_isDragging(false),
      m_hasResult(false),
      m_centerX(0.0),
      m_centerY(0.0),
      m_radius(0.0) {
    m_grid.updateLayout(width, height);
}

void MyCanvas::resetAll() {
    m_grid.resetSelection();
    m_isDragging = false;
    m_hasResult = false;
    m_radius = 0.0;
    m_rasterResult = RasterizationResult();
}

void MyCanvas::onReshape(int width, int height) {
    Canvas::onReshape(width, height);
    m_grid.updateLayout(width, height);
    if (m_hasResult && !m_isDragging) {
        m_rasterResult = CircleRasterizer::rasterize(m_grid, m_centerX, m_centerY, m_radius);
    }
}

void MyCanvas::onMouseButton(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    if (state == GLUT_DOWN) {
        // Reset previous result and store exact center (no grid snapping).
        resetAll();
        m_centerX = static_cast<double>(x);
        m_centerY = static_cast<double>(y);
        m_isDragging = true;
        requestRedraw();
    } else if (state == GLUT_UP && m_isDragging) {
        m_radius = GeometryUtils::distance(m_centerX, m_centerY,
                                           static_cast<double>(x),
                                           static_cast<double>(y));
        m_isDragging = false;
        m_hasResult = (m_radius > GeometryUtils::kEpsilon);

        if (m_hasResult) {
            m_rasterResult = CircleRasterizer::rasterize(m_grid, m_centerX, m_centerY, m_radius);
        } else {
            m_grid.resetSelection();
            m_rasterResult = RasterizationResult();
        }
        requestRedraw();
    }
}

void MyCanvas::onMouseMotion(int x, int y) {
    if (!m_isDragging) {
        return;
    }
    m_radius = GeometryUtils::distance(m_centerX, m_centerY,
                                       static_cast<double>(x),
                                       static_cast<double>(y));
    requestRedraw();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y) {
    if (key == 'c' || key == 'C') {
        resetAll();
        requestRedraw();
        return;
    }
    Canvas::onKeyboard(key, x, y);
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

    // Render preview or finalized circles.
    if (m_isDragging && m_radius > GeometryUtils::kEpsilon) {
        glLineWidth(3.0f);
        drawCircle(static_cast<float>(m_centerX), static_cast<float>(m_centerY),
                   static_cast<float>(m_radius), 0.10f, 0.35f, 0.90f, 96);
        glLineWidth(1.0f);
    } else if (m_hasResult && m_radius > GeometryUtils::kEpsilon) {
        // Original circle: thick blue
        glLineWidth(3.0f);
        drawCircle(static_cast<float>(m_centerX), static_cast<float>(m_centerY),
                   static_cast<float>(m_radius), 0.10f, 0.35f, 0.90f, 96);

        // Inner and outer bounding circles: thin red
        if (m_rasterResult.hasInnerOuter) {
            glLineWidth(1.0f);
            drawCircle(static_cast<float>(m_centerX), static_cast<float>(m_centerY),
                       static_cast<float>(m_rasterResult.innerRadius), 0.85f, 0.15f, 0.15f, 96);
            drawCircle(static_cast<float>(m_centerX), static_cast<float>(m_centerY),
                       static_cast<float>(m_rasterResult.outerRadius), 0.85f, 0.15f, 0.15f, 96);
        }
        glLineWidth(1.0f);
    }

    // Status overlay
    std::ostringstream status;
    status << "Left-Drag: Draw Circle | C: Clear | ESC: Exit";
    if (m_hasResult) {
        status << "  |  Radius: " << static_cast<int>(m_radius + 0.5)
               << " px, Selected: " << m_rasterResult.selectedIndices.size() << " pts";
    }
    drawText(15.0f, static_cast<float>(getHeight() - 22), status.str());

    swapBuffers();
}

} // namespace Articulus

