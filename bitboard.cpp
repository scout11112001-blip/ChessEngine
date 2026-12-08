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


Bitboard PawnMovement(int pieceBit, bool isWhitePawn, Position& position){
    Bitboard checkMask = 0;
    Bitboard result = 0;
    Bitboard allPieces = position.blackPieces | position.whitePieces;
    Bitboard enemyPieces;
    Bitboard enemyEnPassant;
    pair <int, int> startRank;
    int moveSgn;
    if (isWhitePawn) {
        startRank = {7, 16};
        moveSgn = 1;
        enemyPieces = position.blackPieces;
        enemyEnPassant = position.blackEnPassant;
    }
    else {
        startRank = {47, 56};
        moveSgn = -1;
        enemyPieces = position.whitePieces;
        enemyEnPassant = position.whiteEnPassant;
    }
    if (pieceBit > startRank.first && pieceBit < startRank.second){
        for(int move = 8; move <=16; move += 8){
            checkMask = (1ULL << (pieceBit + move * moveSgn));
            if ((checkMask & allPieces) == 0){
                result |= checkMask;
            }
            else{
                break;
            }
        }
    }
    else{
        if ((pieceBit + 8 * moveSgn) >= 0 && (pieceBit + 8 * moveSgn) < 64){
            checkMask = (1ULL << (pieceBit + 8 * moveSgn));
            if ((checkMask & allPieces) == 0){
                result |= checkMask;
            }
        }
    }

    if ((((pieceBit + 7 * moveSgn) >= 0)) && (abs((pieceBit % 8) - ((pieceBit + 7 * moveSgn) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit + 7 * moveSgn));
        if ((checkMask & enemyPieces) || (checkMask & enemyEnPassant)){
            result |= checkMask;
        }
    }
    if ((((pieceBit + 9 * moveSgn) >= 0)) && (abs((pieceBit % 8) - ((pieceBit + 9 * moveSgn) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit + 9 * moveSgn));
        if ((checkMask & enemyPieces) || (checkMask & enemyEnPassant)){
            result |= checkMask;
        }
    }
    return result;
}


Bitboard PawnAttacks(int pieceBit, bool isWhitePawn){
    Bitboard checkMask = 0;
    Bitboard result = 0;
    int moveSgn;
    if (isWhitePawn) {
        moveSgn = 1;
    }
    else {
        moveSgn = -1;
    }

    if (((pieceBit + 7 * moveSgn) < 64 && (pieceBit + 7 * moveSgn) >= 0) &&
        (abs((pieceBit % 8) - ((pieceBit + 7 * moveSgn) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit + 7 * moveSgn));
        result |= checkMask;
    }

    if (((pieceBit + 9 * moveSgn) < 64 && (pieceBit + 9 * moveSgn) >= 0) &&
        (abs((pieceBit % 8) - ((pieceBit + 9 * moveSgn) % 8)) == 1)){
        checkMask = (1ULL << (pieceBit + 9 * moveSgn));
        result |= checkMask;
    }

    return result;
}


Bitboard DangerMask(const Position& position, bool byWhite, int capturedPieceBit){
    Bitboard capturedPiece = 0;
    Bitboard result = 0;
    Bitboard pawns;
    Bitboard knights;
    Bitboard bishops;
    Bitboard rooks;
    Bitboard queens;
    Bitboard sameColourPieces;
    Bitboard enemyPieces;
    if (capturedPieceBit != 99){
        capturedPiece |= (1ULL << capturedPieceBit);
    }
    if (byWhite){
        pawns = position.whitePawns & ~capturedPiece;
        knights = position.whiteKnights & ~capturedPiece;
        bishops = position.whiteBishops & ~capturedPiece;
        rooks = position.whiteRooks & ~capturedPiece;
        queens = position.whiteQueens & ~capturedPiece;
        sameColourPieces = position.whitePieces;
        enemyPieces = position.blackPieces;
    }
    else {
        pawns = position.blackPawns & ~capturedPiece;
        knights = position.blackKnights & ~capturedPiece;
        bishops = position.blackBishops & ~capturedPiece;
        rooks = position.blackRooks & ~capturedPiece;
        queens = position.blackQueens & ~capturedPiece;
        sameColourPieces = position.blackPieces;
        enemyPieces = position.whitePieces;
    }

    while (pawns){
        int pieceBit = lsb(pawns);

        result |= PawnAttacks(pieceBit, byWhite);

        pawns &= pawns - 1;
    }
    while (knights){
        int pieceBit = lsb(knights);

        result |= KnightMovement(pieceBit, sameColourPieces, false);

        knights &= knights - 1;
    }
    while (bishops){
        int pieceBit = lsb(bishops);

        result |= BishopMovement(pieceBit, sameColourPieces, enemyPieces, false);

        bishops &= bishops - 1;
    }
    while (rooks){
        int pieceBit = lsb(rooks);

        result |= RookMovement(pieceBit, sameColourPieces, enemyPieces, false);

        rooks &= rooks - 1;
    }
    while (queens){
        int pieceBit = lsb(queens);

        result |= QueenMovement(pieceBit, sameColourPieces, enemyPieces, false);

        queens &= queens - 1;
    }

    return result;
}


Bitboard KingMovement(int pieceBit, bool isWhiteKing, const Position& position){
    Bitboard checkMask = 0;
    Bitboard result = 0;
    Bitboard dangerMask = 0;
    Bitboard allPieces = position.whitePieces | position.blackPieces;
    Position positionNoKing = position;
    Bitboard sameColourRooks;
    Bitboard sameColourPieces;
    bool castlingRightLeft;
    bool castlingRightRight;
    int enemyKingBit;
    if (isWhiteKing){
        enemyKingBit = lsb(position.blackKing);
        positionNoKing.whitePieces &= ~position.whiteKing;
        dangerMask = DangerMask(positionNoKing, false);
        sameColourRooks = position.whiteRooks;
        sameColourPieces = position.whitePieces;
        castlingRightLeft = position.whiteCastlingRightLeft;
        castlingRightRight= position.whiteCastlingRightRight;
    }
    else {
        enemyKingBit = lsb(position.whiteKing);
        positionNoKing.blackPieces &= ~position.blackKing;
        dangerMask = DangerMask(positionNoKing, true);
        sameColourRooks = position.blackRooks;
        sameColourPieces = position.blackPieces;
        castlingRightLeft = position.blackCastlingRightLeft;
        castlingRightRight= position.blackCastlingRightRight;
    }
    for (int move: possibleKingMoves){
        int enemyKingTargetBit = enemyKingBit + move;
        if ((0 <= enemyKingTargetBit && enemyKingTargetBit < 64) && (abs((enemyKingBit % 8) - (enemyKingTargetBit % 8)) < 2)){
            dangerMask |= (1ULL << enemyKingTargetBit);
        }
    }
    if (castlingRightLeft && (((1ULL << (pieceBit - 1)) & dangerMask) == 0)
        && (((1ULL << (pieceBit - 2)) & dangerMask) == 0)
        && (((1ULL << pieceBit) & dangerMask) == 0)
        && (((1ULL << (pieceBit - 1)) & allPieces) == 0)
        && (((1ULL << (pieceBit - 2)) & allPieces) == 0)
        && (((1ULL << (pieceBit - 3)) & allPieces) == 0)
        && (((1ULL << (pieceBit - 4)) & sameColourRooks))){
        result |= (1ULL << (pieceBit - 2));
    }
    if (castlingRightRight && (((1ULL << (pieceBit + 1)) & dangerMask) == 0)
        && (((1ULL << (pieceBit + 2)) & dangerMask) == 0)
        && (((1ULL << pieceBit) & dangerMask) == 0)
        && (((1ULL << (pieceBit + 1)) & allPieces) == 0)
        && (((1ULL << (pieceBit + 2)) & allPieces) == 0)
        && (((1ULL << (pieceBit + 3)) & sameColourRooks))){
        result |= (1ULL << (pieceBit + 2));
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

    bool isWhite = position.isWhitesMove;
    Bitboard& sameColourPawns = isWhite ? position.whitePawns : position.blackPawns;
    Bitboard& sameColourKnights = isWhite ? position.whiteKnights : position.blackKnights;
    Bitboard& sameColourBishops = isWhite ? position.whiteBishops : position.blackBishops;
    Bitboard& sameColourRooks = isWhite ? position.whiteRooks : position.blackRooks;
    Bitboard& sameColourQueens = isWhite ? position.whiteQueens : position.blackQueens;
    Bitboard& sameColourKing = isWhite ? position.whiteKing : position.blackKing;
    Bitboard& sameColourPieces = isWhite ? position.whitePieces : position.blackPieces;
    Bitboard& enemyPawns = isWhite ? position.blackPawns : position.whitePawns;
    Bitboard& enemyKnights = isWhite ? position.blackKnights : position.whiteKnights;
    Bitboard& enemyBishops = isWhite ? position.blackBishops : position.whiteBishops;
    Bitboard& enemyRooks = isWhite ? position.blackRooks : position.whiteRooks;
    Bitboard& enemyQueens = isWhite ? position.blackQueens : position.whiteQueens;
    Bitboard& enemyKing = isWhite ? position.blackKing : position.whiteKing;
    Bitboard& enemyPieces = isWhite ? position.blackPieces : position.whitePieces;
    Bitboard& sameColourEnPassant = isWhite ? position.whiteEnPassant : position.blackEnPassant;
    Bitboard& enemyEnPassant = isWhite ? position.blackEnPassant : position.whiteEnPassant;
    bool& castlingRightLeft = isWhite ? position.whiteCastlingRightLeft : position.blackCastlingRightLeft;
    bool& castlingRightRight = isWhite ? position.whiteCastlingRightRight : position.blackCastlingRightRight;
    bool& sameColourKingInCheck = isWhite ? position.whiteKingInCheck : position.blackKingInCheck;
    bool& enemyKingInCheck = isWhite ? position.blackKingInCheck : position.whiteKingInCheck;
    int promotionRow = isWhite ? 0 : 7;
    int castlingRow = isWhite ? 7 : 0;
    int moveSgn = isWhite ? 1 : -1;

    if (pieceMask & sameColourPawns){
        control = Piece::Pawn;
    }
    if (pieceMask & sameColourKnights){
        control = Piece::Knight;
    }
    if (pieceMask & sameColourBishops){
        control = Piece::Bishop;
    }
    if (pieceMask & sameColourRooks){
        control = Piece::Rook;
    }
    if (pieceMask & sameColourQueens){
        control = Piece::Queen;
    }
    if (pieceMask & sameColourKing){
        control = Piece::King;
    }
    if (control == Piece::None) return false;

    switch (control) {
    case Piece::Pawn:
        if (y2 == promotionRow) {
            if (targetMask & PawnMovement(pieceBit, isWhite, position)) {
                DeletePiece(x1, y1, sameColourPawns);
                DeletePiece(x1, y1, sameColourPieces);
                SetPiece(x2, y2, sameColourQueens);
                SetPiece(x2, y2, sameColourPieces);
                if (DangerMask(position, !isWhite, targetBit) & sameColourKing) {
                    DeletePiece(x2, y2, sameColourQueens);
                    DeletePiece(x2, y2, sameColourPieces);
                    SetPiece(x1, y1, sameColourPawns);
                    SetPiece(x1, y1, sameColourPieces);
                    return false;
                }
                irreversible = true;
                sameColourKingInCheck = false;
                break;
            } else {
                return false;
            }
        } else {
            if (targetMask & PawnMovement(pieceBit, isWhite, position)) {
                bool isEnPassant = targetMask & enemyEnPassant;
                int capturedPieceBit = targetBit;
                int enPassantCapturedBit = 0;

                if (isEnPassant) {
                    enPassantCapturedBit = CordsToBit(x2, y2 + moveSgn);
                    capturedPieceBit = enPassantCapturedBit;
                }
                DeletePiece(x1, y1, sameColourPawns);
                DeletePiece(x1, y1, sameColourPieces);
                SetPiece(x2, y2, sameColourPawns);
                SetPiece(x2, y2, sameColourPieces);
                if (isEnPassant) {
                    DeletePiece(x2, y2 + moveSgn, enemyPieces);
                    DeletePiece(x2, y2 + moveSgn, enemyPawns);
                }
                if (DangerMask(position, !isWhite, capturedPieceBit) & sameColourKing) {
                    DeletePiece(x2, y2, sameColourPawns);
                    DeletePiece(x2, y2, sameColourPieces);
                    SetPiece(x1, y1, sameColourPawns);
                    SetPiece(x1, y1, sameColourPieces);
                    if (isEnPassant) {
                        SetPiece(x2, y2 + moveSgn, enemyPieces);
                        SetPiece(x2, y2 + moveSgn, enemyPawns);
                    }
                    return false;
                }
                sameColourKingInCheck = false;
                if (abs(y1 - y2) == 2) {
                    sameColourEnPassant = (1ULL << CordsToBit(x1, y1 - moveSgn));
                }
                irreversible = true;
                break;
            } else {
                return false;
            }
        }
    case Piece::Knight:
        if (targetMask & KnightMovement(pieceBit, sameColourPieces, true)){
            DeletePiece(x1, y1, sameColourKnights);
            DeletePiece(x1, y1, sameColourPieces);
            SetPiece(x2, y2, sameColourKnights);
            SetPiece(x2, y2, sameColourPieces);
            if(DangerMask(position, !isWhite, targetBit) & sameColourKing){
                DeletePiece(x2, y2, sameColourKnights);
                DeletePiece(x2, y2, sameColourPieces);
                SetPiece(x1, y1, sameColourKnights);
                SetPiece(x1, y1, sameColourPieces);
                return false;
            }
            sameColourKingInCheck = false;
            break;
        }
        else{
            return false;
        }
    case Piece::Bishop:
        if (targetMask & BishopMovement(pieceBit, sameColourPieces, enemyPieces, true)){
            DeletePiece(x1, y1, sameColourBishops);
            DeletePiece(x1, y1, sameColourPieces);
            SetPiece(x2, y2, sameColourBishops);
            SetPiece(x2, y2, sameColourPieces);
            if(DangerMask(position, !isWhite, targetBit) & sameColourKing){
                DeletePiece(x2, y2, sameColourBishops);
                DeletePiece(x2, y2, sameColourPieces);
                SetPiece(x1, y1, sameColourBishops);
                SetPiece(x1, y1, sameColourPieces);
                return false;
            }
            sameColourKingInCheck = false;
            break;
        }
        else{
            return false;
        }
    case Piece::Rook:
        if (targetMask & RookMovement(pieceBit, sameColourPieces, enemyPieces, true)){
            DeletePiece(x1, y1, sameColourRooks);
            DeletePiece(x1, y1, sameColourPieces);
            SetPiece(x2, y2, sameColourRooks);
            SetPiece(x2, y2, sameColourPieces);
            if(DangerMask(position, !isWhite, targetBit) & sameColourKing){
                DeletePiece(x2, y2, sameColourRooks);
                DeletePiece(x2, y2, sameColourPieces);
                SetPiece(x1, y1, sameColourRooks);
                SetPiece(x1, y1, sameColourPieces);
                return false;
            }
            sameColourKingInCheck = false;
            break;
        }
        else{
            return false;
        }
    case Piece::Queen:
        if (targetMask & QueenMovement(pieceBit, sameColourPieces, enemyPieces, true)){
            DeletePiece(x1, y1, sameColourQueens);
            DeletePiece(x1, y1, sameColourPieces);
            SetPiece(x2, y2, sameColourQueens);
            SetPiece(x2, y2, sameColourPieces);
            if(DangerMask(position, !isWhite, targetBit) & sameColourKing){
                DeletePiece(x2, y2, sameColourQueens);
                DeletePiece(x2, y2, sameColourPieces);
                SetPiece(x1, y1, sameColourQueens);
                SetPiece(x1, y1, sameColourPieces);
                return false;
            }
            sameColourKingInCheck = false;
            break;
        }
        else{
            return false;
        }
    case Piece::King:
        if (targetMask & KingMovement(pieceBit, isWhite, position)){
            DeletePiece(x1, y1, sameColourKing);
            DeletePiece(x1, y1, sameColourPieces);
            SetPiece(x2, y2, sameColourKing);
            SetPiece(x2, y2, sameColourPieces);
            if(DangerMask(position, !isWhite, targetBit) & sameColourKing){
                DeletePiece(x2, y2, sameColourKing);
                DeletePiece(x2, y2, sameColourPieces);
                SetPiece(x1, y1, sameColourKing);
                SetPiece(x1, y1, sameColourPieces);
                return false;
            }
            if(pieceBit - targetBit == 2){
                DeletePiece(0, castlingRow, sameColourRooks);
                DeletePiece(0, castlingRow, sameColourPieces);
                SetPiece(3, castlingRow, sameColourRooks);
                SetPiece(3, castlingRow, sameColourPieces);
            }
            if(pieceBit - targetBit == -2){
                DeletePiece(7, castlingRow, sameColourRooks);
                DeletePiece(7, castlingRow, sameColourPieces);
                SetPiece(5, castlingRow, sameColourRooks);
                SetPiece(5, castlingRow, sameColourPieces);
            }
            castlingRightLeft = false;
            castlingRightRight = false;
            sameColourKingInCheck = false;
            break;
        }
        else{
            return false;
        }
    default:
        return false;
    }
    if (enemyKing & DangerMask(position, isWhite)){
        enemyKingInCheck = true;
    }

    if (targetMask & enemyPieces){
        irreversible = true;
        DeletePiece(x2, y2, enemyPieces);
        if (targetMask & enemyPawns){
            DeletePiece(x2, y2, enemyPawns);
        }
        if (targetMask & enemyKnights){
            DeletePiece(x2, y2, enemyKnights);
        }
        if (targetMask & enemyBishops){
            DeletePiece(x2, y2, enemyBishops);
        }
        if (targetMask & enemyRooks){
            DeletePiece(x2, y2, enemyRooks);
        }
        if (targetMask & enemyQueens){
            DeletePiece(x2, y2, enemyQueens);
        }
    }
    position.isWhitesMove = !isWhite;
    enemyEnPassant = 0;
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
