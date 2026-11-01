#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "board.h"
#include <QMainWindow>
#include "chessboardwidget.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class ChessEngine;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::ChessEngine *ui;
    Board board;
    ChessBoardWidget* chessboardwidget = new ChessBoardWidget(board, this);
};

#endif // MAINWINDOW_H
