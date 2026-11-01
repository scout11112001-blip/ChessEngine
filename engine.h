#ifndef ENGINE_H
#define ENGINE_H

#include "bitboard.h"

struct MoveCoords {
    int fromX, fromY, toX, toY;
};
inline constexpr float INF = 1000000000.0f;
int MateCondition(Position& position);
float GetEval(Position& position);
void GenerateLegalMoves(Position& position);
bool MoveRule(int x1, int y1, int x2, int y2, Position& position);
float AlphaBeta(Position& position, int depth, float alpha, float beta, bool white, vector<std::uint64_t>& hashBranchHistory);
MoveCoords FindBestMove(Position position, int depth, int threads);

#endif