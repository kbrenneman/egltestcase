#include "openglrenderer.h"

const char *vertexShaderSource = "#version 330 core\n"
                                 "layout (location = 0) in vec3 aPos;\n"
                                 "void main()\n"
                                 "{\n"
                                 "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
                                 "}\n";
const char *fragmentShaderSource = "#version 330 core\n"
                                   "out vec4 FragColor;\n"
                                   "void main()\n"
                                   "{\n"
                                   "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
                                   "}\n";

OpenGLRenderer::OpenGLRenderer(QWidget *parent)
    : QWindow((QWindow*)nullptr)
{
    QSurfaceFormat format;
    setSurfaceType(QWindow::OpenGLSurface);
    format.setVersion(3, 2);
    format.setProfile(QSurfaceFormat::OpenGLContextProfile::CoreProfile);
    format.setRenderableType(QSurfaceFormat::OpenGL);
    setFormat(format);

    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, QOverload<>::of(&OpenGLRenderer::render));
    timer->start(1000/60);
}

OpenGLRenderer::~OpenGLRenderer() {
    context->makeCurrent(this);
    context->doneCurrent();
}

void
OpenGLRenderer::exposeEvent(QExposeEvent *event)
{
    Q_UNUSED(event);

    context = new QOpenGLContext(this);
    context->setFormat(format());
    if (!context->create())
        qFatal() << "create failed";
    if (!context->makeCurrent(this))
        qFatal() << "makeCurrent failed";

    glw.initializeOpenGLFunctions();

    unsigned int vertexShader = glw.glCreateShader(GL_VERTEX_SHADER);
    glw.glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glw.glCompileShader(vertexShader);
    int success;
    char infoLog[512];
    glw.glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glw.glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        qFatal() << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog;
    }
    unsigned int fragmentShader = glw.glCreateShader(GL_FRAGMENT_SHADER);
    glw.glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glw.glCompileShader(fragmentShader);
    glw.glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glw.glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        qFatal() << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog;
    }
    shaderProgram = glw.glCreateProgram();
    glw.glAttachShader(shaderProgram, vertexShader);
    glw.glAttachShader(shaderProgram, fragmentShader);
    glw.glLinkProgram(shaderProgram);
    glw.glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glw.glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        qFatal() << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog;
    }
    glw.glDeleteShader(vertexShader);
    glw.glDeleteShader(fragmentShader);

    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f,  0.5f, 0.0f
    };

    glw.glGenVertexArrays(1, &VAO);
    glw.glGenBuffers(1, &VBO);
    glw.glBindVertexArray(VAO);

    glw.glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glw.glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glw.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glw.glEnableVertexAttribArray(0);

    glw.glBindBuffer(GL_ARRAY_BUFFER, 0);

    glw.glBindVertexArray(0);
}

void
OpenGLRenderer::render()
{
    if (!context)
        return;

    glw.glViewport(0, 0, size().width(), size().height());

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glw.glUseProgram(shaderProgram);
    glw.glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    context->swapBuffers(this);
}
