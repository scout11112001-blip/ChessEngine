#include "chessboardwidget.h"
#include "board.h"
#include <QApplication>
#include <QPainter>
#include <QPainterPath>
#include <QTimer>
#include "bitboard.h"
#include "zobrist.h"
#include "engine.h"

const int cellSize = 100;
int selectedCell[2];
bool isCellSelected = false;
int previousMoveCell[2] = {99, 99};
int previouspreviousMoveCell[2] = {99, 99};

static QPixmap makeGlyphPixmap(ushort glyph, bool isWhite)
{
    const qreal ratio = qApp->devicePixelRatio();
    QPixmap pixmap(QSize(cellSize, cellSize) * ratio);
    pixmap.setDevicePixelRatio(ratio);
    pixmap.fill(Qt::transparent);

    QFont font;
    font.setFamilies({"Apple Symbols", "Segoe UI Symbol", "DejaVu Sans"});
    font.setPixelSize(cellSize);

    QPainterPath path;
    path.addText(0, 0, font, QString(QChar(glyph)));
    const QPointF cellCenter(cellSize / 2.0, cellSize / 2.0);
    path.translate(cellCenter - path.boundingRect().center());

    const QColor dark(28, 28, 26);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    if (isWhite) p.strokePath(path, QPen(dark, 3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.fillPath(path, isWhite ? QColor(Qt::white) : dark);
    p.end();
    return pixmap;
}

ChessBoardWidget::ChessBoardWidget(Board& board, QWidget* parent)
    : QWidget(parent), board(board), enginePosition() {
    whitePawn.load(":/pieces/pieces/WhitePawn.png");
    whiteBishop.load(":/pieces/pieces/WhiteBishop.png");
    whiteKnight.load(":/pieces/pieces/WhiteKnight.png");
    whiteRook.load(":/pieces/pieces/WhiteRook.png");
    whiteQueen.load(":/pieces/pieces/WhiteQueen.png");
    whiteKing.load(":/pieces/pieces/WhiteKing.png");

    blackPawn.load(":/pieces/pieces/BlackPawn.png");
    blackBishop.load(":/pieces/pieces/BlackBishop.png");
    blackKnight.load(":/pieces/pieces/BlackKnight.png");
    blackRook.load(":/pieces/pieces/BlackRook.png");
    blackQueen.load(":/pieces/pieces/BlackQueen.png");
    blackKing.load(":/pieces/pieces/BlackKing.png");
    // pieces/ is optional: any image that failed to load gets a Unicode symbol.
    if (whiteKing.isNull())   whiteKing   = makeGlyphPixmap(0x265A, true);
    if (whiteQueen.isNull())  whiteQueen  = makeGlyphPixmap(0x265B, true);
    if (whiteRook.isNull())   whiteRook   = makeGlyphPixmap(0x265C, true);
    if (whiteBishop.isNull()) whiteBishop = makeGlyphPixmap(0x265D, true);
    if (whiteKnight.isNull()) whiteKnight = makeGlyphPixmap(0x265E, true);
    if (whitePawn.isNull())   whitePawn   = makeGlyphPixmap(0x265F, true);
    if (blackKing.isNull())   blackKing   = makeGlyphPixmap(0x265A, false);
    if (blackQueen.isNull())  blackQueen  = makeGlyphPixmap(0x265B, false);
    if (blackRook.isNull())   blackRook   = makeGlyphPixmap(0x265C, false);
    if (blackBishop.isNull()) blackBishop = makeGlyphPixmap(0x265D, false);
    if (blackKnight.isNull()) blackKnight = makeGlyphPixmap(0x265E, false);
    if (blackPawn.isNull())   blackPawn   = makeGlyphPixmap(0x265F, false);

    connect(&engineWatcher, &QFutureWatcher<MoveCoords>::finished, this, &ChessBoardWidget::onEngineFinished);
}


void ChessBoardWidget::paintEvent(QPaintEvent* event){
    Q_UNUSED(event);
    QPainter painter(this);
    for (int x = 0; x < 8; x++){
        for (int y = 0; y < 8; y++){
            if ((x == previousMoveCell[0] & y == previousMoveCell[1]) || (x == previouspreviousMoveCell[0] & y == previouspreviousMoveCell[1])){
                painter.setBrush(Qt::darkYellow);

            }
            else {
                if ((x + y) % 2 == 0) {
                    painter.setBrush(Qt::white);
                }
                else {
                    painter.setBrush(Qt::darkGray);
                }
            }
            painter.drawRect(
                x * cellSize,
                y * cellSize,
                cellSize,
                cellSize
                );

            Board::Pieces piece = board.ReturnPieceType(x, y);

            switch (piece)
            {
            case Board::Pieces::White_Pawn:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, whitePawn);
                break;

            case Board::Pieces::White_Knight:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, whiteKnight);
                break;

            case Board::Pieces::White_Bishop:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, whiteBishop);
                break;

            case Board::Pieces::White_Rook:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, whiteRook);
                break;

            case Board::Pieces::White_Queen:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, whiteQueen);
                break;

            case Board::Pieces::White_King:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, whiteKing);
                break;


            case Board::Pieces::Black_Pawn:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, blackPawn);
                break;

            case Board::Pieces::Black_Knight:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, blackKnight);
                break;

            case Board::Pieces::Black_Bishop:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, blackBishop);
                break;

            case Board::Pieces::Black_Rook:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, blackRook);
                break;

            case Board::Pieces::Black_Queen:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, blackQueen);
                break;

            case Board::Pieces::Black_King:
                painter.drawPixmap(x * cellSize, y * cellSize, cellSize, cellSize, blackKing);
                break;


            case Board::Pieces::Empty:
                break;
            }
        }
    }
}


void ChessBoardWidget::mousePressEvent(QMouseEvent* event)
{
    if (!enginePosition.isWhitesMove) return;

    int mouseX = event->position().x();
    int mouseY = event->position().y();
    int boardX = mouseX / cellSize;
    int boardY = mouseY / cellSize;

    if (isCellSelected) {
        if (board.MovePiece(selectedCell[0], selectedCell[1], boardX, boardY)) {
            if (MoveRule(selectedCell[0], selectedCell[1], boardX, boardY, enginePosition)){
                hashPositionHistory.push_back(ZobristKey(enginePosition));
            }
            previouspreviousMoveCell[0] = selectedCell[0];
            previouspreviousMoveCell[1] = selectedCell[1];
            previousMoveCell[0] = boardX;
            previousMoveCell[1] = boardY;
            update();
            makeEngineMove();
        }
        isCellSelected = false;
    } else {
        if (board.ReturnPieceType(boardX, boardY) == Board::Pieces::Empty) {
            return;
        }
        isCellSelected = true;
        selectedCell[0] = boardX;
        selectedCell[1] = boardY;
    }
}

void ChessBoardWidget::makeEngineMove() {
    const int depth = 8;
    const int threads = 5;
    engineWatcher.setFuture(QtConcurrent::run([pos = enginePosition, depth, threads]
                                              { return FindBestMove(pos, depth, threads); }));
}

void ChessBoardWidget::onEngineFinished(){
    MoveCoords best = engineWatcher.result();
    if (best.fromX == -1) {
        return;
    }
    if (board.MovePiece(best.fromX, best.fromY, best.toX, best.toY)) {
        if (MoveRule(best.fromX, best.fromY, best.toX, best.toY, enginePosition)){
            hashPositionHistory.push_back(ZobristKey(enginePosition));
        }
        previouspreviousMoveCell[0] = best.fromX;
        previouspreviousMoveCell[1] = best.fromY;
        previousMoveCell[0] = best.toX;
        previousMoveCell[1] = best.toY;
        update();
    }
}
