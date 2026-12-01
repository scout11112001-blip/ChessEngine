#include "bitboard.h"
#include <cstdlib>
#include <deque>

Position::Position()
   : whitePawns(0x000000000000FF00ULL),
    whiteKnights((1ULL << 1) | (1ULL << 6)),
    whiteBishops((1ULL << 2) | (1ULL << 5)),
    whiteRooks((1ULL << 0) | (1ULL << 7)),
    whiteQueens(1ULL << 3),
    whiteKing(1ULL << 4),
    whitePieces(0x000000000000FF00ULL | (1ULL << 1) | (1ULL << 6) | (1ULL << 2) | (1ULL << 5) | (1ULL << 0) | (1ULL << 7) | 1ULL << 3 | 1ULL << 4),

    blackPawns(0x00FF000000000000ULL),
    blackKnights((1ULL << 57) | (1ULL << 62)),
    blackBishops((1ULL << 58) | (1ULL << 61)),
    blackRooks((1ULL << 56) | (1ULL << 63)),
    blackQueens(1ULL << 59),
    blackKing(1ULL << 60),
    blackPieces(0x00FF000000000000ULL | (1ULL << 57) | (1ULL << 62) | (1ULL << 58) | (1ULL << 61) | (1ULL << 56) | (1ULL << 63) | 1ULL << 59 | 1ULL << 60),

    whiteEnPassant(0),
    blackEnPassant(0),

    whiteCastlingRightLeft(true),
    whiteCastlingRightRight(true),
    blackCastlingRightLeft(true),
    blackCastlingRightRight(true),
    whiteKingInCheck(false),
    blackKingInCheck(false),

    isWhitesMove(true),

    moveOrder(),

    movesForDraw(0)
    {
    }


const int possibleKingMoves[8] = {-9, -8, -7, -1, 1, 7, 8, 9};
const int possibleKnightMoves[8] = {-17, -15, -10, -6, 6, 10, 15, 17};


int CordsToBit (int x, int y){
    return x + (7 - y) * 8;
};

pair<int, int> BitToCords (int b){
    int ya = b / 8;
    int x = b % 8;

    int y = (7-ya);
    return {x, y};
};


void SetPiece (int x, int y, Bitboard& board){
    int bit = CordsToBit(x, y);
    Bitboard mask = (1ULL << bit);
    board |= mask;
};

void DeletePiece (int x, int y, Bitboard& board){
    int bit = CordsToBit(x, y);
    Bitboard mask = (1ULL << bit);
    board &= ~mask;
};


Bitboard KnightMovement(int pieceBit, const Bitboard& sameColourPieces, bool moveMode){
    Bitboard checkMask = 0;
    Bitboard result = 0;
    for (int move : possibleKnightMoves){
        int targetBit = pieceBit + move;
        if ((0 <= targetBit && targetBit < 64) && (abs((pieceBit % 8) - (targetBit % 8)) <= 2)){
            checkMask = (1ULL << targetBit);
            if (moveMode){
                if ((checkMask & sameColourPieces) == 0){
                    result |= checkMask;
                };
            }
            else{
                result |= checkMask;
            }
        };
    }

    return result;
};


Bitboard RookMovement(int pieceBit, const Bitboard& sameColourPieces, const Bitboard& differentColourPieces, bool moveMode) {
    Bitboard allPieces = sameColourPieces | differentColourPieces;
    Bitboard checkMask = 0;
    Bitboard result = 0;
    Bitboard RANK = RANKS[pieceBit / 8];
    Bitboard FILE = FILES[pieceBit % 8];

    for (int move = 1; move < 8; move++) {
        int targetBit = pieceBit + move;

        if (targetBit > 63) {
            break;
        }

        checkMask = (1ULL << targetBit);

        if (checkMask & RANK) {
            if ((checkMask & allPieces) == 0) {
                result |= checkMask;
            }
            else {
                if(moveMode){
                    if (checkMask & differentColourPieces) {
                        result |= checkMask;
                        break;
                    }
                    else{
                        break;
                    }
                }
                else{
                    result |= checkMask;
                    break;
                }
            }
        }
        else {
            break;
        }
    }

    for (int move = 1; move < 8; move++) {
        int targetBit = pieceBit - move;

        if (targetBit < 0) {
            break;
        }

        checkMask = (1ULL << targetBit);

        if (checkMask & RANK) {
            if ((checkMask & allPieces) == 0) {
                result |= checkMask;
            }
            else {
                if(moveMode){
                    if (checkMask & differentColourPieces) {
                        result |= checkMask;
                        break;
                    }
                    else{
                        break;
                    }
                }
                else{
                    result |= checkMask;
                    break;
                }
            }
        }
        else {
            break;
        }
    }


    for (int move = 8; move < 64; move += 8){
        int targetBit = pieceBit + move;

        if (targetBit > 63) {
            break;
        }

        checkMask = (1ULL << targetBit);

        if (checkMask & FILE) {
            if ((checkMask & allPieces) == 0) {
                result |= checkMask;
            }
            else {
                if(moveMode){
                    if (checkMask & differentColourPieces) {
                        result |= checkMask;
                        break;
                    }
                    else{
                        break;
                    }
                }
                else{
                    result |= checkMask;
                    break;
                }
            }
        }
        else {
            break;
        }

    }

    for (int move = 8; move < 64; move += 8){
        int targetBit = pieceBit - move;

        if (targetBit < 0) {
            break;
        }

        checkMask = (1ULL << targetBit);

        if (checkMask & FILE) {
            if ((checkMask & allPieces) == 0) {
                result |= checkMask;
            }
            else {
                if(moveMode){
                    if (checkMask & differentColourPieces) {
                        result |= checkMask;
                        break;
                    }
                    else{
                        break;
                    }
                }
                else{
                    result |= checkMask;
                    break;
                }
            }
        }
        else {
            break;
        }

    }

    return result;

}


Bitboard BishopMovement(int pieceBit, const Bitboard& sameColourPieces, const Bitboard& differentColourPieces, bool moveMode) {
    Bitboard allPieces = sameColourPieces | differentColourPieces;
    Bitboard checkMask = 0;
    Bitboard result = 0;
    Bitboard MAIN_DIAGONAL = 0;
    Bitboard ANTI_DIAGONAL = 0;


    Bitboard pieceMask = (1ULL << pieceBit);
    for (Bitboard mask : MAIN_DIAGONALS){
        if (pieceMask & mask){
            MAIN_DIAGONAL = mask;
            break;
        };
    }
    for (Bitboard mask : ANTI_DIAGONALS){
        if (pieceMask & mask){
            ANTI_DIAGONAL = mask;
            break;
        };
    }

    for (int move = 9; move <= 63; move += 9){
        int targetBit = pieceBit + move;

        if (targetBit > 63) {
            break;
        }

        checkMask = (1ULL << targetBit);

        if (checkMask & ANTI_DIAGONAL) {
            if ((checkMask & allPieces) == 0) {
                result |= checkMask;
            }
            else {
                if(moveMode){
                    if (checkMask & differentColourPieces) {
                        result |= checkMask;
                        break;
                    }
                    else {
                        break;
                    }
                }
                else{
                    result |= checkMask;
                    break;
                }
            }
        }
        else {
            break;
        }
    }

    for (int move = 9; move <= 63; move += 9){
        int targetBit = pieceBit - move;

        if (targetBit < 0) {
            break;
        }

        checkMask = (1ULL << targetBit);

        if (checkMask & ANTI_DIAGONAL) {
            if ((checkMask & allPieces) == 0) {
                result |= checkMask;
            }
            else {
                if(moveMode){
                    if (checkMask & differentColourPieces) {
                        result |= checkMask;
                        break;
                    }
                    else {
                        break;
                    }
                }
                else{
                    result |= checkMask;
                    break;
                }
            }
        }
        else {
            break;
        }
    }

    for (int move = 7; move <= 49; move += 7){
        int targetBit = pieceBit + move;

        if (targetBit > 63) {
            break;
        }

        checkMask = (1ULL << targetBit);

        if (checkMask & MAIN_DIAGONAL) {
            if ((checkMask & allPieces) == 0) {
                result |= checkMask;
            }
            else {
                if(moveMode){
                    if (checkMask & differentColourPieces) {
                        result |= checkMask;
                        break;
                    }
                    else {
                        break;
                    }
                }
                else{
                    result |= checkMask;
                    break;
                }
            }
        }
        else {
            break;
        }
    }

    for (int move = 7; move <= 49; move += 7){
        int targetBit = pieceBit - move;

        if (targetBit < 0) {
            break;
        }

        checkMask = (1ULL << targetBit);

        if (checkMask & MAIN_DIAGONAL) {
            if ((checkMask & allPieces) == 0) {
                result |= checkMask;
            }
            else {
                if(moveMode){
                    if (checkMask & differentColourPieces) {
                        result |= checkMask;
                        break;
                    }
                    else {
                        break;
                    }
                }
                else{
                    result |= checkMask;
                    break;
                }
            }
        }
        else {
            break;
        }
    }

    return result;
}


Bitboard QueenMovement(int pieceBit, const Bitboard& sameColourPieces, const Bitboard& differentColourPieces, bool moveMode){
    Bitboard result = RookMovement(pieceBit, sameColourPieces, differentColourPieces, moveMode) |
                      BishopMovement(pieceBit, sameColourPieces, differentColourPieces, moveMode);

    return result;
}


Bitboard WhitePawnMovement(int pieceBit, const Bitboard& blackPieces, const Bitboard& whitePieces, Position& position){
    Bitboard checkMask = 0;
    Bitboard result = 0;
    Bitboard allPieces = blackPieces | whitePieces;
    if (pieceBit > 7 && pieceBit < 16){
        for(int move = 8; move <=16; move += 8){
            checkMask = (1ULL << (pieceBit + move));
            if ((checkMask & allPieces) == 0){
                result |= checkMask;
            }
            else{
                break;
            }
        }
    }
    else{
        if ((pieceBit + 8) < 64){
            checkMask = (1ULL << (pieceBit + 8));
            if ((checkMask & allPieces) == 0){
                result |= checkMask;
            }
        }
    }

    if ((((pieceBit + 7) < 64)) && (abs((pieceBit % 8) - ((pieceBit + 7) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit + 7));
        if ((checkMask & position.blackPieces) || (checkMask & position.blackEnPassant)){
            result |= checkMask;
        }
    }
    if ((((pieceBit + 9) < 64)) && (abs((pieceBit % 8) - ((pieceBit + 9) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit + 9));
        if ((checkMask & position.blackPieces) || (checkMask & position.blackEnPassant)){
            result |= checkMask;
        }
    }
    return result;
}


Bitboard BlackPawnMovement(int pieceBit, const Bitboard& blackPieces, const Bitboard& whitePieces, Position& position){
    Bitboard checkMask = 0;
    Bitboard result = 0;
    Bitboard allPieces = blackPieces | whitePieces;
    if (pieceBit > 47 && pieceBit < 56){
        for(int move = 8; move <=16; move += 8){
            checkMask = (1ULL << (pieceBit - move));
            if ((checkMask & allPieces) == 0){
                result |= checkMask;
            }
            else{
                break;
            }
        }
    }
    else{
        if ((pieceBit - 8) >= 0){
            checkMask = (1ULL << (pieceBit - 8));
            if ((checkMask & allPieces) == 0){
                result |= checkMask;
            }
        }
    }

    if ((((pieceBit - 7) >= 0)) && (abs((pieceBit % 8) - ((pieceBit - 7) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit - 7));
        if ((checkMask & position.whitePieces) || (checkMask & position.whiteEnPassant)){
            result |= checkMask;
        }
    }
    if ((((pieceBit - 9) >= 0)) && (abs((pieceBit % 8) - ((pieceBit - 9) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit - 9));
        if ((checkMask & position.whitePieces) || (checkMask & position.whiteEnPassant)){
            result |= checkMask;
        }
    }
    return result;
}


Bitboard WhitePawnAttacks(int pieceBit){
    Bitboard checkMask = 0;
    Bitboard result = 0;

    if (((pieceBit + 7) < 64) &&
        (abs((pieceBit % 8) - ((pieceBit + 7) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit + 7));
        result |= checkMask;
    }

    if (((pieceBit + 9) < 64) &&
        (abs((pieceBit % 8) - ((pieceBit + 9) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit + 9));
        result |= checkMask;
    }

    return result;
}


Bitboard BlackPawnAttacks(int pieceBit){
    Bitboard checkMask = 0;
    Bitboard result = 0;

    if (((pieceBit - 7) >= 0) &&
        (abs((pieceBit % 8) - ((pieceBit - 7) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit - 7));
        result |= checkMask;
    }

    if (((pieceBit - 9) >= 0) &&
        (abs((pieceBit % 8) - ((pieceBit - 9) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit - 9));
        result |= checkMask;
    }

    return result;
}


Bitboard WhiteDangerMask(const Position& position, int capturedPieceBit){
    Bitboard capturedPiece = 0;
        if (capturedPieceBit != 99){
        capturedPiece |= (1ULL << capturedPieceBit);
        }
        Bitboard pawns = position.whitePawns & ~capturedPiece;
        Bitboard knights = position.whiteKnights & ~capturedPiece;
        Bitboard bishops = position.whiteBishops & ~capturedPiece;
        Bitboard rooks = position.whiteRooks & ~capturedPiece;
        Bitboard queens = position.whiteQueens & ~capturedPiece;
    Bitboard result = 0;

    while (pawns){
        int pieceBit = lsb(pawns);

        result |= WhitePawnAttacks(pieceBit);

        pawns &= pawns - 1;
    };
    while (knights){
        int pieceBit = lsb(knights);

        result |= KnightMovement(pieceBit, position.whitePieces, false);

        knights &= knights - 1;
    };
    while (bishops){
        int pieceBit = lsb(bishops);

        result |= BishopMovement(pieceBit, position.whitePieces, position.blackPieces, false);

        bishops &= bishops - 1;
    };
    while (rooks){
        int pieceBit = lsb(rooks);

        result |= RookMovement(pieceBit, position.whitePieces, position.blackPieces, false);

        rooks &= rooks - 1;
    };
    while (queens){
        int pieceBit = lsb(queens);

        result |= QueenMovement(pieceBit, position.whitePieces, position.blackPieces, false);

        queens &= queens - 1;
    };

    return result;
}


Bitboard BlackDangerMask(const Position& position, int capturedPieceBit){
    Bitboard capturedPiece = 0;
    if (capturedPieceBit != 99){
        capturedPiece |= (1ULL << capturedPieceBit);
    }
    Bitboard pawns = position.blackPawns & ~capturedPiece;
    Bitboard knights = position.blackKnights & ~capturedPiece;
    Bitboard bishops = position.blackBishops & ~capturedPiece;
    Bitboard rooks = position.blackRooks & ~capturedPiece;
    Bitboard queens = position.blackQueens & ~capturedPiece;
    Bitboard result = 0;

    while (pawns){
        int pieceBit = lsb(pawns);

        result |= BlackPawnAttacks(pieceBit);

        pawns &= pawns - 1;
    };
    while (knights){
        int pieceBit = lsb(knights);

        result |= KnightMovement(pieceBit, position.blackPieces, false);

        knights &= knights - 1;
    };
    while (bishops){
        int pieceBit = lsb(bishops);

        result |= BishopMovement(pieceBit, position.blackPieces, position.whitePieces, false);

        bishops &= bishops - 1;
    };
    while (rooks){
        int pieceBit = lsb(rooks);

        result |= RookMovement(pieceBit, position.blackPieces, position.whitePieces, false);

        rooks &= rooks - 1;
    };
    while (queens){
        int pieceBit = lsb(queens);

        result |= QueenMovement(pieceBit, position.blackPieces, position.whitePieces, false);

        queens &= queens - 1;
    };

    return result;
}


Bitboard KingMovement(int pieceBit, const Bitboard& sameColourPieces, bool isWhiteKing, const Position& position){
    Bitboard checkMask = 0;
    Bitboard result = 0;
    Bitboard dangerMask = 0;
    Bitboard allPieces = position.whitePieces | position.blackPieces;
    if (isWhiteKing){
        int enemyKingBit = lsb(position.blackKing);
        Position positionNoKing = position;
        positionNoKing.whitePieces &= ~position.whiteKing;
        dangerMask = BlackDangerMask(positionNoKing);
        for (int move: possibleKingMoves){
            int enemyKingTargetBit = enemyKingBit + move;
            if ((0 <= enemyKingTargetBit && enemyKingTargetBit < 64) && (abs((enemyKingBit % 8) - (enemyKingTargetBit % 8)) < 2)){
                dangerMask |= (1ULL << enemyKingTargetBit);
            }
        }
        if (position.whiteCastlingRightLeft && (((1ULL << (pieceBit - 1)) & dangerMask) == 0)
            && (((1ULL << (pieceBit - 2)) & dangerMask) == 0)
            && (((1ULL << pieceBit) & dangerMask) == 0)
            && (((1ULL << (pieceBit - 1)) & allPieces) == 0)
            && (((1ULL << (pieceBit - 2)) & allPieces) == 0)
            && (((1ULL << (pieceBit - 3)) & allPieces) == 0)
            && (((1ULL << (pieceBit - 4)) & position.whiteRooks))){
            result |= (1ULL << (pieceBit - 2));
        }
        if (position.whiteCastlingRightRight && (((1ULL << (pieceBit + 1)) & dangerMask) == 0)
            && (((1ULL << (pieceBit + 2)) & dangerMask) == 0)
            && (((1ULL << pieceBit) & dangerMask) == 0)
            && (((1ULL << (pieceBit + 1)) & allPieces) == 0)
            && (((1ULL << (pieceBit + 2)) & allPieces) == 0)
            && (((1ULL << (pieceBit + 3)) & position.whiteRooks))){
            result |= (1ULL << (pieceBit + 2));
        }
    }
    else{
        int enemyKingBit = lsb(position.whiteKing);
        Position positionNoKing = position;
        positionNoKing.blackPieces &= ~position.blackKing;
        dangerMask = WhiteDangerMask(positionNoKing);
        for (int move: possibleKingMoves){
            int enemyKingTargetBit = enemyKingBit + move;
            if ((0 <= enemyKingTargetBit && enemyKingTargetBit < 64) && (abs((enemyKingBit % 8) - (enemyKingTargetBit % 8)) < 2)){
                dangerMask |= (1ULL << enemyKingTargetBit);
            }
        }
        if (position.blackCastlingRightLeft && (((1ULL << (pieceBit - 1)) & dangerMask) == 0)
            && (((1ULL << (pieceBit - 2)) & dangerMask) == 0)
            && (((1ULL << pieceBit) & dangerMask) == 0)
            && (((1ULL << (pieceBit - 1)) & allPieces) == 0)
            && (((1ULL << (pieceBit - 2)) & allPieces) == 0)
            && (((1ULL << (pieceBit - 3)) & allPieces) == 0)
            && (((1ULL << (pieceBit - 4)) & position.blackRooks))){
            result |= (1ULL << (pieceBit - 2));
        }
        if (position.blackCastlingRightRight && (((1ULL << (pieceBit + 1)) & dangerMask) == 0)
            && (((1ULL << (pieceBit + 2)) & dangerMask) == 0)
            && (((1ULL << pieceBit) & dangerMask) == 0)
            && (((1ULL << (pieceBit + 1)) & allPieces) == 0)
            && (((1ULL << (pieceBit + 2)) & allPieces) == 0)
            && (((1ULL << (pieceBit + 3)) & position.blackRooks))){
            result |= (1ULL << (pieceBit + 2));
        }
    }

    for (int move : possibleKingMoves){
        int targetBit = pieceBit + move;
        if ((0 <= targetBit && targetBit < 64) && (abs((pieceBit % 8) - (targetBit % 8)) < 2)){
            checkMask = (1ULL << targetBit);
            if (((checkMask & sameColourPieces) == 0) && ((checkMask & dangerMask) == 0)){
                result |= checkMask;
            };
        };
    }



    return result;
}


bool MoveRule(int x1, int y1, int x2, int y2, Position& position){
    int pieceBit = CordsToBit(x1, y1);
    int targetBit = CordsToBit(x2, y2);
    Bitboard pieceMask = (1ULL << pieceBit);
    Bitboard targetMask = (1ULL << targetBit);
    bool result;
    enum class Piece {
        None,
        Pawn,
        Knight,
        Bishop,
        Rook,
        Queen,
        King,
    };
    Piece control = Piece::None;
    bool irreversible = false;

    if (position.isWhitesMove){
        if (pieceMask & position.whitePawns){
            control = Piece::Pawn;
        }
        if (pieceMask & position.whiteKnights){
            control = Piece::Knight;
        }
        if (pieceMask & position.whiteBishops){
            control = Piece::Bishop;
        }
        if (pieceMask & position.whiteRooks){
            control = Piece::Rook;
        }
        if (pieceMask & position.whiteQueens){
            control = Piece::Queen;
        }
        if (pieceMask & position.whiteKing){
            control = Piece::King;
        }
        if (control == Piece::None) return false;

        switch (control) {
        case Piece::Pawn:
            if (y2 == 0) {
                if (targetMask & WhitePawnMovement(pieceBit, position.blackPieces, position.whitePieces, position)) {
                    DeletePiece(x1, y1, position.whitePawns);
                    DeletePiece(x1, y1, position.whitePieces);
                    SetPiece(x2, y2, position.whiteQueens);
                    SetPiece(x2, y2, position.whitePieces);
                    if (BlackDangerMask(position, targetBit) & position.whiteKing) {
                        DeletePiece(x2, y2, position.whiteQueens);
                        DeletePiece(x2, y2, position.whitePieces);
                        SetPiece(x1, y1, position.whitePawns);
                        SetPiece(x1, y1, position.whitePieces);
                        return false;
                    }
                    irreversible = true;
                    position.whiteKingInCheck = false;
                    break;
                } else {
                    return false;
                }
            } else {
                if (targetMask & WhitePawnMovement(pieceBit, position.blackPieces, position.whitePieces, position)) {
                    bool isEnPassant = targetMask & position.blackEnPassant;
                    int capturedPieceBit = targetBit;
                    int enPassantCapturedBit = 0;

                    if (isEnPassant) {
                        enPassantCapturedBit = CordsToBit(x2, y2 + 1);
                        capturedPieceBit = enPassantCapturedBit;
                    }
                    DeletePiece(x1, y1, position.whitePawns);
                    DeletePiece(x1, y1, position.whitePieces);
                    SetPiece(x2, y2, position.whitePawns);
                    SetPiece(x2, y2, position.whitePieces);
                    if (isEnPassant) {
                        DeletePiece(x2, y2 + 1, position.blackPieces);
                        DeletePiece(x2, y2 + 1, position.blackPawns);
                    }
                    if (BlackDangerMask(position, capturedPieceBit) & position.whiteKing) {
                        DeletePiece(x2, y2, position.whitePawns);
                        DeletePiece(x2, y2, position.whitePieces);
                        SetPiece(x1, y1, position.whitePawns);
                        SetPiece(x1, y1, position.whitePieces);
                        if (isEnPassant) {
                            SetPiece(x2, y2 + 1, position.blackPieces);
                            SetPiece(x2, y2 + 1, position.blackPawns);
                        }
                        return false;
                    }
                    position.whiteKingInCheck = false;
                    if (abs(y1 - y2) == 2) {
                        position.whiteEnPassant = (1ULL << CordsToBit(x1, y1 - 1));
                    }
                    irreversible = true;
                    break;
                } else {
                    return false;
                }
            }
        case Piece::Knight:
            if (targetMask & KnightMovement(pieceBit, position.whitePieces, true)){
                DeletePiece(x1, y1, position.whiteKnights);
                DeletePiece(x1, y1, position.whitePieces);
                SetPiece(x2, y2, position.whiteKnights);
                SetPiece(x2, y2, position.whitePieces);
                if(BlackDangerMask(position, targetBit) & position.whiteKing){
                    DeletePiece(x2, y2, position.whiteKnights);
                    DeletePiece(x2, y2, position.whitePieces);
                    SetPiece(x1, y1, position.whiteKnights);
                    SetPiece(x1, y1, position.whitePieces);
                    return false;
                }
                position.whiteKingInCheck = false;
                break;
            }
            else{
                return false;
            }
        case Piece::Bishop:
            if (targetMask & BishopMovement(pieceBit, position.whitePieces, position.blackPieces, true)){
                DeletePiece(x1, y1, position.whiteBishops);
                DeletePiece(x1, y1, position.whitePieces);
                SetPiece(x2, y2, position.whiteBishops);
                SetPiece(x2, y2, position.whitePieces);
                if(BlackDangerMask(position, targetBit) & position.whiteKing){
                    DeletePiece(x2, y2, position.whiteBishops);
                    DeletePiece(x2, y2, position.whitePieces);
                    SetPiece(x1, y1, position.whiteBishops);
                    SetPiece(x1, y1, position.whitePieces);
                    return false;
                }
                position.whiteKingInCheck = false;
                break;
            }
            else{
                return false;
            }
        case Piece::Rook:
            if (targetMask & RookMovement(pieceBit, position.whitePieces, position.blackPieces, true)){
                DeletePiece(x1, y1, position.whiteRooks);
                DeletePiece(x1, y1, position.whitePieces);
                SetPiece(x2, y2, position.whiteRooks);
                SetPiece(x2, y2, position.whitePieces);
                if(BlackDangerMask(position, targetBit) & position.whiteKing){
                    DeletePiece(x2, y2, position.whiteRooks);
                    DeletePiece(x2, y2, position.whitePieces);
                    SetPiece(x1, y1, position.whiteRooks);
                    SetPiece(x1, y1, position.whitePieces);
                    return false;
                }
                position.whiteKingInCheck = false;
                break;
            }
            else{
                return false;
            }
        case Piece::Queen:
            if (targetMask & QueenMovement(pieceBit, position.whitePieces, position.blackPieces, true)){
                DeletePiece(x1, y1, position.whiteQueens);
                DeletePiece(x1, y1, position.whitePieces);
                SetPiece(x2, y2, position.whiteQueens);
                SetPiece(x2, y2, position.whitePieces);
                if(BlackDangerMask(position, targetBit) & position.whiteKing){
                    DeletePiece(x2, y2, position.whiteQueens);
                    DeletePiece(x2, y2, position.whitePieces);
                    SetPiece(x1, y1, position.whiteQueens);
                    SetPiece(x1, y1, position.whitePieces);
                    return false;
                }
                position.whiteKingInCheck = false;
                position.isWhitesMove = false;
                break;
            }
            else{
                return false;
            }
        case Piece::King:
            if (targetMask & KingMovement(pieceBit, position.whitePieces, true, position)){
                DeletePiece(x1, y1, position.whiteKing);
                DeletePiece(x1, y1, position.whitePieces);
                SetPiece(x2, y2, position.whiteKing);
                SetPiece(x2, y2, position.whitePieces);
                if(BlackDangerMask(position, targetBit) & position.whiteKing){
                    DeletePiece(x2, y2, position.whiteKing);
                    DeletePiece(x2, y2, position.whitePieces);
                    SetPiece(x1, y1, position.whiteKing);
                    SetPiece(x1, y1, position.whitePieces);
                    return false;
                }
                if(pieceBit - targetBit == 2){
                    DeletePiece(0, 7, position.whiteRooks);
                    DeletePiece(0, 7, position.whitePieces);
                    SetPiece(3, 7, position.whiteRooks);
                    SetPiece(3, 7, position.whitePieces);
                }
                if(pieceBit - targetBit == -2){
                    DeletePiece(7, 7, position.whiteRooks);
                    DeletePiece(7, 7, position.whitePieces);
                    SetPiece(5, 7, position.whiteRooks);
                    SetPiece(5, 7, position.whitePieces);
                }
                position.whiteCastlingRightLeft = false;
                position.whiteCastlingRightRight = false;
                position.whiteKingInCheck = false;
                break;
            }
            else{
                return false;
            }
        default:
            return false;
        }
        if (position.blackKing & WhiteDangerMask(position)){
            position.blackKingInCheck = true;
        }

        if (targetMask & position.blackPieces){
            irreversible = true;
            DeletePiece(x2, y2, position.blackPieces);
            if (targetMask & position.blackPawns){
                DeletePiece(x2, y2, position.blackPawns);
            }
            if (targetMask & position.blackKnights){
                DeletePiece(x2, y2, position.blackKnights);
            }
            if (targetMask & position.blackBishops){
                DeletePiece(x2, y2, position.blackBishops);
            }
            if (targetMask & position.blackRooks){
                DeletePiece(x2, y2, position.blackRooks);
            }
            if (targetMask & position.blackQueens){
                DeletePiece(x2, y2, position.blackQueens);
            }
        }
        position.isWhitesMove = false;
        position.blackEnPassant = 0;
        position.movesForDraw = irreversible ? 0 : position.movesForDraw + 1;
        if(!(Bitboard(1ULL << 7) & position.whiteRooks)){
            position.whiteCastlingRightRight = false;
        }
        if(!(Bitboard(1ULL << 0) & position.whiteRooks)){
            position.whiteCastlingRightLeft = false;
        }
        if(!(Bitboard(1ULL << 63) & position.blackRooks)){
            position.blackCastlingRightRight = false;
        }
        if(!(Bitboard(1ULL << 56) & position.blackRooks)){
            position.blackCastlingRightLeft = false;
        }
        return true;
    }
    else{
        if (!position.isWhitesMove){
            if (pieceMask & position.blackPawns){
                control = Piece::Pawn;
            }
            if (pieceMask & position.blackKnights){
                control = Piece::Knight;
            }
            if (pieceMask & position.blackBishops){
                control = Piece::Bishop;
            }
            if (pieceMask & position.blackRooks){
                control = Piece::Rook;
            }
            if (pieceMask & position.blackQueens){
                control = Piece::Queen;
            }
            if (pieceMask & position.blackKing){
                control = Piece::King;
            }
            if (control == Piece::None) return false;

            switch (control) {
            case Piece::Pawn:
                if (y2 == 7) {
                    if (targetMask & BlackPawnMovement(pieceBit, position.blackPieces, position.whitePieces, position)) {
                        DeletePiece(x1, y1, position.blackPawns);
                        DeletePiece(x1, y1, position.blackPieces);
                        SetPiece(x2, y2, position.blackQueens);
                        SetPiece(x2, y2, position.blackPieces);
                        if (WhiteDangerMask(position, targetBit) & position.blackKing) {
                            DeletePiece(x2, y2, position.blackQueens);
                            DeletePiece(x2, y2, position.blackPieces);
                            SetPiece(x1, y1, position.blackPawns);
                            SetPiece(x1, y1, position.blackPieces);
                            return false;
                        }
                        position.blackKingInCheck = false;
                        irreversible = true;
                        break;
                    } else {
                        return false;
                    }
                } else {
                    if (targetMask & BlackPawnMovement(pieceBit, position.blackPieces, position.whitePieces, position)) {
                        bool isEnPassant = targetMask & position.whiteEnPassant;
                        int capturedPieceBit = targetBit;
                        int enPassantCapturedBit = 0;

                        if (isEnPassant) {
                            enPassantCapturedBit = CordsToBit(x2, y2 - 1);
                            capturedPieceBit = enPassantCapturedBit;
                        }
                        DeletePiece(x1, y1, position.blackPawns);
                        DeletePiece(x1, y1, position.blackPieces);
                        SetPiece(x2, y2, position.blackPawns);
                        SetPiece(x2, y2, position.blackPieces);
                        if (isEnPassant) {
                            DeletePiece(x2, y2 - 1, position.whitePieces);
                            DeletePiece(x2, y2 - 1, position.whitePawns);
                        }
                        if (WhiteDangerMask(position, capturedPieceBit) & position.blackKing) {
                            DeletePiece(x2, y2, position.blackPawns);
                            DeletePiece(x2, y2, position.blackPieces);
                            SetPiece(x1, y1, position.blackPawns);
                            SetPiece(x1, y1, position.blackPieces);
                            if (isEnPassant) {
                                SetPiece(x2, y2 - 1, position.whitePieces);
                                SetPiece(x2, y2 - 1, position.whitePawns);
                            }
                            return false;
                        }
                        position.blackKingInCheck = false;
                        if (abs(y1 - y2) == 2) {
                            position.blackEnPassant = (1ULL << CordsToBit(x1, y1 + 1));
                        }
                        irreversible = true;
                        break;
                    } else {
                        return false;
                    }
                }
            case Piece::Knight:
                if (targetMask & KnightMovement(pieceBit, position.blackPieces, true)){
                    DeletePiece(x1, y1, position.blackKnights);
                    DeletePiece(x1, y1, position.blackPieces);
                    SetPiece(x2, y2, position.blackKnights);
                    SetPiece(x2, y2, position.blackPieces);
                    if(WhiteDangerMask(position, targetBit) & position.blackKing){
                        DeletePiece(x2, y2, position.blackKnights);
                        DeletePiece(x2, y2, position.blackPieces);
                        SetPiece(x1, y1, position.blackKnights);
                        SetPiece(x1, y1, position.blackPieces);
                        return false;
                    }
                    position.blackKingInCheck = false;
                    break;
                }
                else{
                    return false;
                }
            case Piece::Bishop:
                if (targetMask & BishopMovement(pieceBit, position.blackPieces, position.whitePieces, true)){
                    DeletePiece(x1, y1, position.blackBishops);
                    DeletePiece(x1, y1, position.blackPieces);
                    SetPiece(x2, y2, position.blackBishops);
                    SetPiece(x2, y2, position.blackPieces);
                    if(WhiteDangerMask(position, targetBit) & position.blackKing){
                        DeletePiece(x2, y2, position.blackBishops);
                        DeletePiece(x2, y2, position.blackPieces);
                        SetPiece(x1, y1, position.blackBishops);
                        SetPiece(x1, y1, position.blackPieces);
                        return false;
                    }
                    position.blackKingInCheck = false;
                    break;
                }
                else{
                    return false;
                }
            case Piece::Rook:
                if (targetMask & RookMovement(pieceBit, position.blackPieces, position.whitePieces, true)){
                    DeletePiece(x1, y1, position.blackRooks);
                    DeletePiece(x1, y1, position.blackPieces);
                    SetPiece(x2, y2, position.blackRooks);
                    SetPiece(x2, y2, position.blackPieces);
                    if(WhiteDangerMask(position, targetBit) & position.blackKing){
                        DeletePiece(x2, y2, position.blackRooks);
                        DeletePiece(x2, y2, position.blackPieces);
                        SetPiece(x1, y1, position.blackRooks);
                        SetPiece(x1, y1, position.blackPieces);
                        return false;
                    }
                    position.blackKingInCheck = false;
                    break;
                }
                else{
                    return false;
                }
            case Piece::Queen:
                if (targetMask & QueenMovement(pieceBit, position.blackPieces, position.whitePieces, true)){
                    DeletePiece(x1, y1, position.blackQueens);
                    DeletePiece(x1, y1, position.blackPieces);
                    SetPiece(x2, y2, position.blackQueens);
                    SetPiece(x2, y2, position.blackPieces);
                    if(WhiteDangerMask(position, targetBit) & position.blackKing){
                        DeletePiece(x2, y2, position.blackQueens);
                        DeletePiece(x2, y2, position.blackPieces);
                        SetPiece(x1, y1, position.blackQueens);
                        SetPiece(x1, y1, position.blackPieces);
                        return false;
                    }
                    position.blackKingInCheck = false;
                    break;
                }
                else{
                    return false;
                }
            case Piece::King:
                if (targetMask & KingMovement(pieceBit, position.blackPieces, false, position)){
                    DeletePiece(x1, y1, position.blackKing);
                    DeletePiece(x1, y1, position.blackPieces);
                    SetPiece(x2, y2, position.blackKing);
                    SetPiece(x2, y2, position.blackPieces);
                    if(WhiteDangerMask(position, targetBit) & position.blackKing){
                        DeletePiece(x2, y2, position.blackKing);
                        DeletePiece(x2, y2, position.blackPieces);
                        SetPiece(x1, y1, position.blackKing);
                        SetPiece(x1, y1, position.blackPieces);
                        return false;
                    }
                    if(pieceBit - targetBit == 2){
                        DeletePiece(0, 0, position.blackRooks);
                        DeletePiece(0, 0, position.blackPieces);
                        SetPiece(3, 0, position.blackRooks);
                        SetPiece(3, 0, position.blackPieces);
                    }
                    if(pieceBit - targetBit == -2){
                        DeletePiece(7, 0, position.blackRooks);
                        DeletePiece(7, 0, position.blackPieces);
                        SetPiece(5, 0, position.blackRooks);
                        SetPiece(5, 0, position.blackPieces);
                    }
                    position.blackCastlingRightLeft = false;
                    position.blackCastlingRightRight = false;
                    position.blackKingInCheck = false;
                    position.isWhitesMove = true;
                    break;
                }
                else{
                    return false;
                }
            default:
                return false;
            }
            if (position.whiteKing & BlackDangerMask(position)){
                position.whiteKingInCheck = true;
            }

            if (targetMask & position.whitePieces){
                DeletePiece(x2, y2, position.whitePieces);
                irreversible = true;
                if (targetMask & position.whitePawns){
                    DeletePiece(x2, y2, position.whitePawns);
                }
                if (targetMask & position.whiteKnights){
                    DeletePiece(x2, y2, position.whiteKnights);
                }
                if (targetMask & position.whiteBishops){
                    DeletePiece(x2, y2, position.whiteBishops);
                }
                if (targetMask & position.whiteRooks){
                    DeletePiece(x2, y2, position.whiteRooks);
                }
                if (targetMask & position.whiteQueens){
                    DeletePiece(x2, y2, position.whiteQueens);
                }
            }
            position.isWhitesMove = true;
            position.whiteEnPassant = 0;
            position.movesForDraw = irreversible ? 0 : position.movesForDraw + 1;
            if(!(Bitboard(1ULL << 7) & position.whiteRooks)){
                position.whiteCastlingRightRight = false;
            }
            if(!(Bitboard(1ULL << 0) & position.whiteRooks)){
                position.whiteCastlingRightLeft = false;
            }
            if(!(Bitboard(1ULL << 63) & position.blackRooks)){
                position.blackCastlingRightRight = false;
            }
            if(!(Bitboard(1ULL << 56) & position.blackRooks)){
                position.blackCastlingRightLeft = false;
            }
            return true;
        }
    }
}
