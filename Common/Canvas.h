#ifndef CANVAS_H
#define CANVAS_H

#if defined(_WIN32) && !defined(NOMINMAX)
#define NOMINMAX
#endif

#if defined(__has_include)
#  if __has_include(<GL/glut.h>)
#    include <GL/glut.h>
#  else
#    include "glut.h"
#  endif
#else
#  include <GL/glut.h>
#endif

#include <string>

namespace Articulus {

/**
 * @brief Base OpenGL/GLUT canvas framework managing window lifecycle,
 * rendering helpers, and input callbacks (including active mouse motion).
 */
class Canvas {
public:
    Canvas(int width, int height, const std::string& title);
    virtual ~Canvas();

    /**
     * @brief Initializes GLUT, creates the window, registers callbacks, and enters the main loop.
     */
    void run(int argc, char** argv);

    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }

protected:
    // Rendering helpers
    void clearCanvas() const;
    void swapBuffers() const;
    void requestRedraw() const;

    void drawPoint(float x, float y, float r, float g, float b, float pointSize = 6.0f) const;
    void drawCircle(float cx, float cy, float radius, float r, float g, float b, int segments = 72) const;
    void drawText(float x, float y, const std::string& text, float r = 0.15f, float g = 0.15f, float b = 0.15f) const;

    // Virtual event handlers for derived canvases
    virtual void onDisplay() = 0;
    virtual void onReshape(int width, int height);
    virtual void onMouseButton(int button, int state, int x, int y);
    virtual void onMouseMotion(int x, int y);
    virtual void onKeyboard(unsigned char key, int x, int y);

private:
    static void displayCallback();
    static void reshapeCallback(int width, int height);
    static void mouseCallback(int button, int state, int x, int y);
    static void motionCallback(int x, int y);
    static void keyboardCallback(unsigned char key, int x, int y);

    static Canvas* s_instance;

    int m_width;
    int m_height;
    std::string m_title;
};

} // namespace Articulus

#endif // CANVAS_H

