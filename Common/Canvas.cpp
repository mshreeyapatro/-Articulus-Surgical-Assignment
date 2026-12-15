#include "Canvas.h"
#include "GeometryUtils.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace Articulus {

Canvas* Canvas::s_instance = nullptr;

Canvas::Canvas(int width, int height, const std::string& title)
    : m_width(std::max(1, width)),
      m_height(std::max(1, height)),
      m_title(title) {
    s_instance = this;
}

Canvas::~Canvas() {
    if (s_instance == this) {
        s_instance = nullptr;
    }
}

void Canvas::run(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(m_width, m_height);
    glutInitWindowPosition(100, 100);
    glutCreateWindow(m_title.c_str());

    // White canvas background with smooth points/lines
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutDisplayFunc(Canvas::displayCallback);
    glutReshapeFunc(Canvas::reshapeCallback);
    glutMouseFunc(Canvas::mouseCallback);
    glutMotionFunc(Canvas::motionCallback);
    glutKeyboardFunc(Canvas::keyboardCallback);

    onReshape(m_width, m_height);
    glutMainLoop();
}

void Canvas::clearCanvas() const {
    glClear(GL_COLOR_BUFFER_BIT);
}

void Canvas::swapBuffers() const {
    glutSwapBuffers();
}

void Canvas::requestRedraw() const {
    glutPostRedisplay();
}

void Canvas::drawPoint(float x, float y, float r, float g, float b, float pointSize) const {
    glColor3f(r, g, b);
    glPointSize(pointSize);
    glBegin(GL_POINTS);
    glVertex2f(x, y);
    glEnd();
}

void Canvas::drawCircle(float cx, float cy, float radius, float r, float g, float b, int segments) const {
    if (radius <= 0.0f || segments < 3) {
        return;
    }
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
    const double step = (2.0 * GeometryUtils::kPi) / static_cast<double>(segments);
    for (int i = 0; i < segments; ++i) {
        const double theta = step * static_cast<double>(i);
        const float px = cx + static_cast<float>(static_cast<double>(radius) * std::cos(theta));
        const float py = cy + static_cast<float>(static_cast<double>(radius) * std::sin(theta));
        glVertex2f(px, py);
    }
    glEnd();
}

void Canvas::drawText(float x, float y, const std::string& text, float r, float g, float b) const {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (char ch : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, ch);
    }
}

void Canvas::onReshape(int width, int height) {
    m_width = std::max(1, width);
    m_height = std::max(1, height);

    glViewport(0, 0, m_width, m_height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, static_cast<double>(m_width), 0.0, static_cast<double>(m_height));
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Canvas::onMouseButton(int /*button*/, int /*state*/, int /*x*/, int /*y*/) {
}

void Canvas::onMouseMotion(int /*x*/, int /*y*/) {
}

void Canvas::onKeyboard(unsigned char key, int /*x*/, int /*y*/) {
    if (key == 27) { // ESC
        std::exit(0);
    }
}

void Canvas::displayCallback() {
    if (s_instance != nullptr) {
        s_instance->onDisplay();
    }
}

void Canvas::reshapeCallback(int width, int height) {
    if (s_instance != nullptr) {
        s_instance->onReshape(width, height);
    }
}

void Canvas::mouseCallback(int button, int state, int x, int y) {
    if (s_instance != nullptr) {
        const int canvasY = s_instance->m_height - y;
        s_instance->onMouseButton(button, state, x, canvasY);
    }
}

void Canvas::motionCallback(int x, int y) {
    if (s_instance != nullptr) {
        const int canvasY = s_instance->m_height - y;
        s_instance->onMouseMotion(x, canvasY);
    }
}

void Canvas::keyboardCallback(unsigned char key, int x, int y) {
    if (s_instance != nullptr) {
        const int canvasY = s_instance->m_height - y;
        s_instance->onKeyboard(key, x, canvasY);
    }
}

} // namespace Articulus

