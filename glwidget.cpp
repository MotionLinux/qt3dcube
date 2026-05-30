#include "glwidget.h"

#include <QOpenGLFunctions>
#include <QWheelEvent>
#include <QtMath>

// 各面の頂点と色
struct Face {
    float verts[4][3];
    float color[3];
};

static const Face kFaces[] = {
    // 前面 (赤)
    {{{ 1, 1, 1}, {-1, 1, 1}, {-1,-1, 1}, { 1,-1, 1}}, {0.9f, 0.2f, 0.2f}},
    // 背面 (緑)
    {{{-1, 1,-1}, { 1, 1,-1}, { 1,-1,-1}, {-1,-1,-1}}, {0.2f, 0.8f, 0.3f}},
    // 上面 (青)
    {{{ 1, 1,-1}, {-1, 1,-1}, {-1, 1, 1}, { 1, 1, 1}}, {0.2f, 0.4f, 0.9f}},
    // 下面 (黄)
    {{{-1,-1,-1}, { 1,-1,-1}, { 1,-1, 1}, {-1,-1, 1}}, {0.9f, 0.8f, 0.1f}},
    // 右面 (マゼンタ)
    {{{ 1, 1,-1}, { 1, 1, 1}, { 1,-1, 1}, { 1,-1,-1}}, {0.8f, 0.2f, 0.8f}},
    // 左面 (シアン)
    {{{-1, 1, 1}, {-1, 1,-1}, {-1,-1,-1}, {-1,-1, 1}}, {0.1f, 0.8f, 0.8f}},
};

GLWidget::GLWidget(QWidget *parent) : QOpenGLWidget(parent)
{
    setMinimumSize(480, 480);
    setWindowTitle("3D Cube — drag to rotate");
}

void GLWidget::initializeGL()
{
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.12f, 0.12f, 0.14f, 1.0f);
}

void GLWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = float(w) / float(h ? h : 1);
    float fov    = 45.0f * float(M_PI) / 180.0f;
    float near_  = 0.1f, far_ = 100.0f;
    float f      = 1.0f / std::tan(fov / 2.0f);
    float mat[16] = {
        f / aspect, 0,  0,                          0,
        0,          f,  0,                          0,
        0,          0, (far_ + near_)/(near_ - far_),-1,
        0,          0, (2*far_*near_)/(near_ - far_), 0
    };
    glLoadMatrixf(mat);
    glMatrixMode(GL_MODELVIEW);
}

void GLWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -m_zoom);
    glRotatef(m_rotX, 1.0f, 0.0f, 0.0f);
    glRotatef(m_rotY, 0.0f, 1.0f, 0.0f);
    drawCube();
}

void GLWidget::drawCube()
{
    for (const auto &face : kFaces) {
        // 面の塗りつぶし
        glColor3fv(face.color);
        glBegin(GL_QUADS);
        for (int i = 0; i < 4; ++i)
            glVertex3fv(face.verts[i]);
        glEnd();

        // エッジを黒で描画
        glColor3f(0.0f, 0.0f, 0.0f);
        glLineWidth(1.5f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 4; ++i)
            glVertex3fv(face.verts[i]);
        glEnd();
    }
}

void GLWidget::mousePressEvent(QMouseEvent *event)
{
    m_lastPos = event->pos();
}

void GLWidget::mouseMoveEvent(QMouseEvent *event)
{
    QPoint delta = event->pos() - m_lastPos;
    m_lastPos = event->pos();

    if (event->buttons() & Qt::LeftButton) {
        m_rotX += delta.y() * 0.5f;
        m_rotY += delta.x() * 0.5f;
        update();
    }
}

void GLWidget::wheelEvent(QWheelEvent *event)
{
    m_zoom -= event->angleDelta().y() * 0.01f;
    m_zoom = qBound(1.5f, m_zoom, 20.0f);
    update();
}
