#ifndef CANVAS_H
#define CANVAS_H

#include <string>
#include <memory>
#include "glut.h"

//! Canvas represents a 2D window with built-in support for drawing points, circles, and ellipses,
//! as well as handling window refresh, resize, mouse, and keyboard events.
class Canvas
{
public:
    virtual ~Canvas();

    void create(GLuint width, GLuint height, const std::string& title);
    void reshape(GLuint width, GLuint height);

    virtual void display() = 0;
    virtual void onKeyboard(unsigned char key, int x, int y) = 0;
    virtual void onMouseButton(int button, int state, int x, int y) = 0;
    virtual void onMouseMove(int x, int y) {}

    static Canvas& GetInstance();

protected:
    Canvas();
    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;

    void refresh();
    void clear();
    void swapBuffers();

    void drawPoint(GLfloat cx, GLfloat cy, GLfloat pointSize, GLubyte red, GLubyte green, GLubyte blue);
    void drawCircle(GLfloat cx, GLfloat cy, GLfloat radius, GLfloat lineWidth, GLubyte red, GLubyte green, GLubyte blue);
    void drawEllipse(GLfloat cx, GLfloat cy, GLfloat rx, GLfloat ry, GLfloat angleRad,
                     GLfloat lineWidth, GLubyte red, GLubyte green, GLubyte blue);

    static void SetInstance(Canvas* instance);

protected:
    GLuint _width;
    GLuint _height;
    static std::unique_ptr<Canvas> _instance;
};

#endif // CANVAS_H