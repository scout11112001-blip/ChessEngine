#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include "bitboard.h"
#include <QDebug>

using namespace std;

class Board
{
public:
    Board();

    enum class Pieces {
        White_Pawn,
        White_Knight,
        White_Bishop,
        White_Rook,
        White_Queen,
        White_King,
        Black_Pawn,
        Black_Knight,
        Black_Bishop,
        Black_Rook,
        Black_Queen,
        Black_King,
        Empty
    };

    Pieces board[8][8] = {
        // row 8
        {Pieces::Black_Rook,   Pieces::Black_Knight, Pieces::Black_Bishop, Pieces::Black_Queen,
         Pieces::Black_King,   Pieces::Black_Bishop, Pieces::Black_Knight, Pieces::Black_Rook},

        // row 7
        {Pieces::Black_Pawn, Pieces::Black_Pawn, Pieces::Black_Pawn, Pieces::Black_Pawn,
         Pieces::Black_Pawn, Pieces::Black_Pawn, Pieces::Black_Pawn, Pieces::Black_Pawn},

        // row 6
        {Pieces::Empty, Pieces::Empty, Pieces::Empty, Pieces::Empty,
         Pieces::Empty, Pieces::Empty, Pieces::Empty, Pieces::Empty},

        // row 5
        {Pieces::Empty, Pieces::Empty, Pieces::Empty, Pieces::Empty,
         Pieces::Empty, Pieces::Empty, Pieces::Empty, Pieces::Empty},

        // row 4
        {Pieces::Empty, Pieces::Empty, Pieces::Empty, Pieces::Empty,
         Pieces::Empty, Pieces::Empty, Pieces::Empty, Pieces::Empty},

        // row 3
        {Pieces::Empty, Pieces::Empty, Pieces::Empty, Pieces::Empty,
         Pieces::Empty, Pieces::Empty, Pieces::Empty, Pieces::Empty},

        // row 2
        {Pieces::White_Pawn, Pieces::White_Pawn, Pieces::White_Pawn, Pieces::White_Pawn,
         Pieces::White_Pawn, Pieces::White_Pawn, Pieces::White_Pawn, Pieces::White_Pawn},

        // row 1
        {Pieces::White_Rook,   Pieces::White_Knight, Pieces::White_Bishop, Pieces::White_Queen,
         Pieces::White_King,   Pieces::White_Bishop, Pieces::White_Knight, Pieces::White_Rook}
    };

    Pieces ReturnPieceType(int x, int y);

    void DeletePiece(int x, int y);

    bool MovePiece(int x1, int y1, int x2, int y2);
};

#endif // BOARD_H