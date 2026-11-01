#include "board.h"
Position mainPosition;
Board::Board()
{
}

Board::Pieces Board::ReturnPieceType(int x, int y)
{
    return board[y][x];
}

void Board::DeletePiece(int x, int y)
{
    board[y][x] = Pieces::Empty;
}

bool Board::MovePiece(int x1, int y1, int x2, int y2)
{
    if (MoveRule(x1, y1, x2, y2, mainPosition)) {
        Pieces type = ReturnPieceType(x1, y1);
        if((board[y1][x1] == Pieces::White_Pawn) && (board[y2][x2] == Pieces::Empty)){
            DeletePiece(x2, y2 + 1);
        }
        if((board[y1][x1] == Pieces::Black_Pawn) && (board[y2][x2] == Pieces::Empty)){
            DeletePiece(x2, y2 - 1);
        }
        DeletePiece(x1, y1);
        if (type == Pieces::White_Pawn && y2 == 0) {
            board[y2][x2] = Pieces::White_Queen;
            return true;
        }
        if (type == Pieces::Black_Pawn && y2 == 7) {
            board[y2][x2] = Pieces::Black_Queen;
            return true;
        }
        board[y2][x2] = type;
        if (type == Pieces::White_King && -(x2 - x1) == 2) {
            DeletePiece(0, 7);
            board[7][3] = Pieces::White_Rook;
        }
        if (type == Pieces::Black_King && -(x2 - x1) == 2) {
            DeletePiece(0, 0);
            board[0][3] = Pieces::Black_Rook;
        }
        if (type == Pieces::White_King && (x2 - x1) == 2) {
            DeletePiece(7, 7);
            board[7][5] = Pieces::White_Rook;
        }
        if (type == Pieces::Black_King && (x2 - x1) == 2) {
            DeletePiece(7, 0);
            board[0][5] = Pieces::Black_Rook;
        }
        return true;
    }
    return false;
}