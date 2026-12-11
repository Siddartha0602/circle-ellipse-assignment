#include "Canvas.h"
#include <cmath>

std::unique_ptr<Canvas> Canvas::_instance;

Canvas::Canvas()
    : _width(0)
    , _height(0)
{
}

Canvas::~Canvas()
{
}

void Canvas::clear()
{
    glClear(GL_COLOR_BUFFER_BIT);
}

void Canvas::swapBuffers()
{
    glutSwapBuffers();
}

void Canvas::drawPoint(GLfloat cx, GLfloat cy, GLfloat pointSize, GLubyte red, GLubyte green, GLubyte blue)
{
    cy = static_cast<GLfloat>(_height) - cy;
    glPointSize(pointSize);
    glColor3ub(red, green, blue);
    glBegin(GL_POINTS);
    glVertex2f(cx, cy);
    glEnd();
}

void Canvas::drawCircle(GLfloat cx, GLfloat cy, GLfloat radius, GLfloat lineWidth,
                        GLubyte red, GLubyte green, GLubyte blue)
{
    drawEllipse(cx, cy, radius, radius, 0.0f, lineWidth, red, green, blue);
}

void Canvas::drawEllipse(GLfloat cx, GLfloat cy, GLfloat rx, GLfloat ry, GLfloat angleRad,
                         GLfloat lineWidth, GLubyte red, GLubyte green, GLubyte blue)
{
    static constexpr int kNumSlices = 144;
    static const GLfloat kDeltaAngle = 2.0f * std::acos(-1.0f) / kNumSlices;

    cy = static_cast<GLfloat>(_height) - cy;
    const GLfloat cosTheta = std::cos(-angleRad); // Negate angle because Y is flipped in OpenGL
    const GLfloat sinTheta = std::sin(-angleRad);

    glLineWidth(lineWidth);
    glColor3ub(red, green, blue);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < kNumSlices; ++i)
    {
        const GLfloat t = i * kDeltaAngle;
        const GLfloat lx = rx * std::cos(t);
        const GLfloat ly = ry * std::sin(t);
        const GLfloat wx = cx + (lx * cosTheta - ly * sinTheta);
        const GLfloat wy = cy + (lx * sinTheta + ly * cosTheta);
        glVertex2f(wx, wy);
    }
    glEnd();
}

void Canvas::refresh()
{
    glutPostRedisplay();
}

void Canvas::reshape(GLuint width, GLuint height)
{
    _width = (width > 0) ? width : 1;
    _height = (height > 0) ? height : 1;
    glViewport(0, 0, _width, _height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, _width, 0, _height);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

Canvas& Canvas::GetInstance()
{
    return *_instance.get();
}

void Canvas::SetInstance(Canvas* instance)
{
    _instance.reset(instance);
}

namespace
{
    void DisplayFunc() { Canvas::GetInstance().display(); }
    void ReshapeFunc(int width, int height) { Canvas::GetInstance().reshape(width, height); }
    void MouseFunc(int button, int state, int x, int y) { Canvas::GetInstance().onMouseButton(button, state, x, y); }
    void MotionFunc(int x, int y) { Canvas::GetInstance().onMouseMove(x, y); }
    void KeyboardFunc(unsigned char key, int x, int y) { Canvas::GetInstance().onKeyboard(key, x, y); }
}

void Canvas::create(GLuint width, GLuint height, const std::string& title)
{
    static constexpr GLfloat kBackColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    _width = width;
    _height = height;
    glutInitWindowSize(_width, _height);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
    glutCreateWindow(title.c_str());

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glClearColor(kBackColor[0], kBackColor[1], kBackColor[2], kBackColor[3]);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutDisplayFunc(DisplayFunc);
    glutReshapeFunc(ReshapeFunc);
    glutKeyboardFunc(KeyboardFunc);
    glutMouseFunc(MouseFunc);
    glutMotionFunc(MotionFunc);

    Canvas::SetInstance(this);
}