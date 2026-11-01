#ifndef CHESSBOARDWIDGET_H
#define CHESSBOARDWIDGET_H
#include <QWidget>
#include "board.h"
#include <QMouseEvent>
#include "engine.h"
#include <QFutureWatcher>
#include <QtConcurrent>


class ChessBoardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChessBoardWidget(Board& board, QWidget* parent = nullptr);
    QFutureWatcher<MoveCoords> engineWatcher;

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;


private:
    Board& board;

    QPixmap whitePawn;
    QPixmap whiteBishop;
    QPixmap whiteKnight;
    QPixmap whiteRook;
    QPixmap whiteQueen;
    QPixmap whiteKing;
    QPixmap blackPawn;
    QPixmap blackBishop;
    QPixmap blackKnight;
    QPixmap blackRook;
    QPixmap blackQueen;
    QPixmap blackKing;

    Position enginePosition;
    void makeEngineMove();
    void onEngineFinished();
};

#endif // CHESSBOARDWIDGET_H
