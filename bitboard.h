#ifndef BITBOARD_H
#define BITBOARD_H
using namespace std;
#include <vector>
#include <cstdint>
#include <utility>
#include <deque>
using Bitboard = std::uint64_t;

inline int lsb(Bitboard b) {
    return __builtin_ctzll(b);
}

enum class PieceKind {
    Pawn,
    Knight,
    Bishop,
    Rook,
    Queen,
    King
};

struct Move {
    int fromBit;
    int toBit;
    PieceKind MoveType;
};

struct Position{
    Bitboard whitePawns;
    Bitboard whiteKnights;
    Bitboard whiteBishops;
    Bitboard whiteRooks;
    Bitboard whiteQueens;
    Bitboard whiteKing;
    Bitboard whitePieces;

    Bitboard blackPawns;
    Bitboard blackKnights;
    Bitboard blackBishops;
    Bitboard blackRooks;
    Bitboard blackQueens;
    Bitboard blackKing;
    Bitboard blackPieces;

    Bitboard whiteEnPassant;
    Bitboard blackEnPassant;

    bool whiteCastlingRightLeft;
    bool whiteCastlingRightRight;
    bool blackCastlingRightLeft;
    bool blackCastlingRightRight;
    bool whiteKingInCheck;
    bool blackKingInCheck;

    bool isWhitesMove;

    deque<Move> moveOrder;

    int movesForDraw;

    Position();
};

extern Position mainPosition;

inline constexpr Bitboard RANKS[8] = {
    0x00000000000000FFULL,
    0x000000000000FF00ULL,
    0x0000000000FF0000ULL,
    0x00000000FF000000ULL,
    0x000000FF00000000ULL,
    0x0000FF0000000000ULL,
    0x00FF000000000000ULL,
    0xFF00000000000000ULL
};

inline constexpr Bitboard FILES[8] = {(1ULL << 0) | (1ULL << 8) | (1ULL << 16) | (1ULL << 24) | (1ULL << 32) | (1ULL << 40) | (1ULL << 48) | (1ULL << 56),
    (1ULL << 1) | (1ULL << 9) | (1ULL << 17) | (1ULL << 25) | (1ULL << 33) | (1ULL << 41) | (1ULL << 49) | (1ULL << 57),
    (1ULL << 2) | (1ULL << 10) | (1ULL << 18) | (1ULL << 26) | (1ULL << 34) | (1ULL << 42) | (1ULL << 50) | (1ULL << 58),
    (1ULL << 3) | (1ULL << 11) | (1ULL << 19) | (1ULL << 27) | (1ULL << 35) | (1ULL << 43) | (1ULL << 51) | (1ULL << 59),
    (1ULL << 4) | (1ULL << 12) | (1ULL << 20) | (1ULL << 28) | (1ULL << 36) | (1ULL << 44) | (1ULL << 52) | (1ULL << 60),
    (1ULL << 5) | (1ULL << 13) | (1ULL << 21) | (1ULL << 29) | (1ULL << 37) | (1ULL << 45) | (1ULL << 53) | (1ULL << 61),
    (1ULL << 6) | (1ULL << 14) | (1ULL << 22) | (1ULL << 30) | (1ULL << 38) | (1ULL << 46) | (1ULL << 54) | (1ULL << 62),
    (1ULL << 7) | (1ULL << 15) | (1ULL << 23) | (1ULL << 31) | (1ULL << 39) | (1ULL << 47) | (1ULL << 55) | (1ULL << 63)
    };

inline constexpr Bitboard MAIN_DIAGONALS[15] = {
    (1ULL << 0),

    (1ULL << 1) | (1ULL << 8),

    (1ULL << 2) | (1ULL << 9) | (1ULL << 16),

    (1ULL << 3) | (1ULL << 10) | (1ULL << 17) | (1ULL << 24),

    (1ULL << 4) | (1ULL << 11) | (1ULL << 18) | (1ULL << 25) | (1ULL << 32),

    (1ULL << 5) | (1ULL << 12) | (1ULL << 19) | (1ULL << 26) | (1ULL << 33) | (1ULL << 40),

    (1ULL << 6) | (1ULL << 13) | (1ULL << 20) | (1ULL << 27) | (1ULL << 34) | (1ULL << 41) | (1ULL << 48),

    (1ULL << 7) | (1ULL << 14) | (1ULL << 21) | (1ULL << 28) | (1ULL << 35) | (1ULL << 42) | (1ULL << 49) | (1ULL << 56),

    (1ULL << 15) | (1ULL << 22) | (1ULL << 29) | (1ULL << 36) | (1ULL << 43) | (1ULL << 50) | (1ULL << 57),

    (1ULL << 23) | (1ULL << 30) | (1ULL << 37) | (1ULL << 44) | (1ULL << 51) | (1ULL << 58),

    (1ULL << 31) | (1ULL << 38) | (1ULL << 45) | (1ULL << 52) | (1ULL << 59),

    (1ULL << 39) | (1ULL << 46) | (1ULL << 53) | (1ULL << 60),

    (1ULL << 47) | (1ULL << 54) | (1ULL << 61),

    (1ULL << 55) | (1ULL << 62),

    (1ULL << 63)
};

inline constexpr Bitboard ANTI_DIAGONALS[15] = {
    (1ULL << 7),

    (1ULL << 6) | (1ULL << 15),

    (1ULL << 5) | (1ULL << 14) | (1ULL << 23),

    (1ULL << 4) | (1ULL << 13) | (1ULL << 22) | (1ULL << 31),

    (1ULL << 3) | (1ULL << 12) | (1ULL << 21) | (1ULL << 30) | (1ULL << 39),

    (1ULL << 2) | (1ULL << 11) | (1ULL << 20) | (1ULL << 29) | (1ULL << 38) | (1ULL << 47),

    (1ULL << 1) | (1ULL << 10) | (1ULL << 19) | (1ULL << 28) | (1ULL << 37) | (1ULL << 46) | (1ULL << 55),

    (1ULL << 0) | (1ULL << 9) | (1ULL << 18) | (1ULL << 27) | (1ULL << 36) | (1ULL << 45) | (1ULL << 54) | (1ULL << 63),

    (1ULL << 8) | (1ULL << 17) | (1ULL << 26) | (1ULL << 35) | (1ULL << 44) | (1ULL << 53) | (1ULL << 62),

    (1ULL << 16) | (1ULL << 25) | (1ULL << 34) | (1ULL << 43) | (1ULL << 52) | (1ULL << 61),

    (1ULL << 24) | (1ULL << 33) | (1ULL << 42) | (1ULL << 51) | (1ULL << 60),

    (1ULL << 32) | (1ULL << 41) | (1ULL << 50) | (1ULL << 59),

    (1ULL << 40) | (1ULL << 49) | (1ULL << 58),

    (1ULL << 48) | (1ULL << 57),

    (1ULL << 56)
};

inline constexpr Bitboard CENTER_LARGE = (1ULL << 16) | (1ULL << 40) | (1ULL << 17) | (1ULL << 25) | (1ULL << 33) | (1ULL << 41)
    | (1ULL << 18) | (1ULL << 26) | (1ULL << 34) | (1ULL << 42) | (1ULL << 19) | (1ULL << 27) | (1ULL << 35) | (1ULL << 43)
    | (1ULL << 20) | (1ULL << 28) | (1ULL << 36) | (1ULL << 44) | (1ULL << 21) | (1ULL << 29) | (1ULL << 37) | (1ULL << 45);

inline constexpr Bitboard CENTER_SMALL = (1ULL << 27) | (1ULL << 35) | (1ULL << 28) | (1ULL << 36);

extern const int possibleKingMoves[8];
extern const int possibleKnightMoves[8];

int CordsToBit (int x, int y);
pair<int, int> BitToCords (int b);

void SetPiece (int x, int y, Bitboard& board);

void DeletePiece (int x, int y, Bitboard& board);

Bitboard KnightMovement(int pieceBit, const Bitboard& sameColourPieces, bool moveMode);

Bitboard RookMovement(int pieceBit, const Bitboard& sameColourPieces, const Bitboard& differentColourPieces, bool moveMode);

Bitboard BishopMovement(int pieceBit, const Bitboard& sameColourPieces, const Bitboard& differentColourPieces, bool moveMode);

Bitboard QueenMovement(int pieceBit, const Bitboard& sameColourPieces, const Bitboard& differentColourPieces, bool moveMode);

Bitboard WhitePawnMovement(int pieceBit, const Bitboard& blackPieces, const Bitboard& whitePieces, Position& position);

Bitboard BlackPawnMovement(int pieceBit, const Bitboard& blackPieces, const Bitboard& whitePieces,  Position& position);

Bitboard WhitePawnAttacks(int pieceBit);

Bitboard BlackPawnAttacks(int pieceBit);

Bitboard WhiteDangerMask(const Position& position, int capturedPieceBit = 99);

Bitboard BlackDangerMask(const Position& position, int capturedPieceBit = 99);

Bitboard KingMovement(int pieceBit, const Bitboard& sameColourPieces, bool isWhiteKing, const Position& position);

bool MoveRule(int x1, int y1, int x2, int y2, Position& position);

#endif // BITBOARD_H
