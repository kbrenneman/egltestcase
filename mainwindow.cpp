#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "openglrenderer.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle(QString("Qt %1 on %2").arg(qVersion()).arg(QApplication::platformName()));

    auto renderer = new OpenGLRenderer(this);
    auto current = this->createWindowContainer(renderer);
    current->setFocusPolicy(Qt::NoFocus);
    current->setFocusProxy(this);
    current->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    current->setAttribute(Qt::WA_AlwaysStackOnTop);

    ui->verticalLayout->addWidget(current);
}

MainWindow::~MainWindow()
{
    delete ui;
}
