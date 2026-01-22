#ifndef OPENGLRENDERER_H
#define OPENGLRENDERER_H

#include <QWindow>
#include <QTimer>
#include <QOpenGLContext>
#include <QOpenGLExtraFunctions>

class OpenGLRenderer : public QWindow
{
    Q_OBJECT

public:
    OpenGLRenderer(QWidget *parent = nullptr);
    ~OpenGLRenderer();

protected:
    void exposeEvent(QExposeEvent *event) override;

private:
    QOpenGLContext *context;
    QOpenGLExtraFunctions glw;
    unsigned int shaderProgram, VBO, VAO;

    void initialize();

private slots:
    void render();
};

#endif // OPENGLRENDERER_H
