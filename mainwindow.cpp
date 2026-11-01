#include "mainwindow.h"
#include "./ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ChessEngine)
{
    ui->setupUi(this);
    setCentralWidget(chessboardwidget);
    setFixedSize(800, 825);
}

MainWindow::~MainWindow()
{
    delete ui;
}