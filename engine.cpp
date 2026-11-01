#include "engine.h"
#include "bitboard.h"
#include <cstdlib>
#include <algorithm>
#include <thread>
#include "zobrist.h"

int MateCondition(Position& position){
    Bitboard attackingPawn = 0;
    Bitboard attackingKnight = 0;
    Bitboard attackingRook = 0;
    Bitboard attackingBishop = 0;
    Bitboard attackingQueen = 0;
    int whiteKingBit = lsb(position.whiteKing);
    int blackKingBit = lsb(position.blackKing);
    Bitboard kingMainDiagonal = 0;
    Bitboard kingAntiDiagonal = 0;
    Bitboard kingFile = 0;
    Bitboard kingRank = 0;
    bool doubleCheck = false;
    bool attackOnRank = false;
    bool attackOnFile = false;
    bool attackOnMainDiagonal = false;
    bool attackOnAntiDiagonal = false;

    if (position.blackKingInCheck){
        for (Bitboard diagonal:MAIN_DIAGONALS){
            if (diagonal & position.blackKing){
                kingMainDiagonal |= diagonal;
            }
        }
        for (Bitboard diagonal:ANTI_DIAGONALS){
            if (diagonal & position.blackKing){
                kingAntiDiagonal |= diagonal;
            }
        }
        for (Bitboard file:FILES){
            if (file & position.blackKing){
                kingFile |= file;
            }
        }
        for (Bitboard rank:RANKS){
            if (rank & position.blackKing){
                kingRank |= rank;
            }
        }

        Bitboard whitePawnCheck = position.whitePawns;
        while(whitePawnCheck){
            int pawnBit = lsb(whitePawnCheck);
            if ((abs((pawnBit % 8) - (blackKingBit % 8)) == 1) &&
                (((blackKingBit - pawnBit) == 7) ||
                ((blackKingBit - pawnBit) == 9))){
                attackingPawn |= (1ULL << pawnBit);
                break;
            }
            whitePawnCheck &= whitePawnCheck -1;
        }
        Bitboard whiteKnightCheck = position.whiteKnights;
        while(whiteKnightCheck){
            int knightBit = lsb(whiteKnightCheck);
            if ((abs((knightBit % 8) - (blackKingBit % 8)) <= 2) &&
                (((knightBit - blackKingBit) == -17) ||
                ((knightBit - blackKingBit) == -15) ||
                ((knightBit - blackKingBit) == -10) ||
                ((knightBit - blackKingBit) == -6) ||
                ((knightBit - blackKingBit) == 17) ||
                ((knightBit - blackKingBit) == 15) ||
                ((knightBit - blackKingBit) == 10) ||
                ((knightBit - blackKingBit) == 6))){
                attackingKnight |= (1ULL << knightBit);
                break;
            }
            whiteKnightCheck &= whiteKnightCheck -1;
        }
        Bitboard pieceMask = 0;
        Bitboard whiteRookCheck = position.whiteRooks;
        Bitboard whiteQueenCheck = position.whiteQueens;
        while(whiteRookCheck){// FILE
            int rookBit = lsb(whiteRookCheck);
            pieceMask = (1ULL << rookBit);
            if ((pieceMask & kingFile) &&
                (RookMovement(rookBit, position.whitePieces, position.blackPieces, true) & position.blackKing)){
                if (((attackingPawn != 0) + (attackingKnight != 0) + (attackingBishop != 0) + (attackingRook != 0) + (attackingQueen != 0)) == 2){
                    doubleCheck = true;
                }
                attackingRook = (1ULL << rookBit);
                attackOnFile = true;
                break;
            }
            whiteRookCheck &= whiteRookCheck -1;
        }
        while(whiteQueenCheck){// FILE
            int queenBit = lsb(whiteQueenCheck);
            pieceMask = (1ULL << queenBit);
            if ((pieceMask & kingFile) &&
                (RookMovement(queenBit, position.whitePieces, position.blackPieces, true) & position.blackKing)){
                if (((attackingPawn != 0) + (attackingKnight != 0) + (attackingBishop != 0) + (attackingRook != 0) + (attackingQueen != 0)) == 2){
                    doubleCheck = true;
                }
                attackingQueen = (1ULL << queenBit);
                attackOnFile = true;
                break;
            }
            whiteQueenCheck &= whiteQueenCheck -1;
        }
        whiteRookCheck = position.whiteRooks;
        whiteQueenCheck = position.whiteQueens;
        while(whiteRookCheck){// RANK
            int rookBit = lsb(whiteRookCheck);
            pieceMask = (1ULL << rookBit);
            if ((pieceMask & kingRank) &&
                (RookMovement(rookBit, position.whitePieces, position.blackPieces, true) & position.blackKing)){
                if (((attackingPawn != 0) + (attackingKnight != 0) + (attackingBishop != 0) + (attackingRook != 0) + (attackingQueen != 0)) == 2){
                    doubleCheck = true;
                }
                attackingRook = (1ULL << rookBit);
                attackOnRank = true;
                break;
            }
            whiteRookCheck &= whiteRookCheck -1;
        }
        while(whiteQueenCheck){// RANK
            int queenBit = lsb(whiteQueenCheck);
            pieceMask = (1ULL << queenBit);
            if ((pieceMask & kingRank) &&
                (RookMovement(queenBit, position.whitePieces, position.blackPieces, true) & position.blackKing)){
                if (((attackingPawn != 0) + (attackingKnight != 0) + (attackingBishop != 0) + (attackingRook != 0) + (attackingQueen != 0)) == 2){
                    doubleCheck = true;
                }
                attackingQueen = (1ULL << queenBit);
                attackOnRank = true;
                break;
            }
            whiteQueenCheck &= whiteQueenCheck -1;
        }
        Bitboard whiteBishopCheck = position.whiteBishops;
        whiteQueenCheck = position.whiteQueens;
        while(whiteBishopCheck){// MAIN_DIAGONAL
            int bishopBit = lsb(whiteBishopCheck);
            pieceMask = (1ULL << bishopBit);
            if ((pieceMask & kingMainDiagonal) &&
                (BishopMovement(bishopBit, position.whitePieces, position.blackPieces, true) & position.blackKing)){
                if (((attackingPawn != 0) + (attackingKnight != 0) + (attackingBishop != 0) + (attackingRook != 0) + (attackingQueen != 0)) == 2){
                    doubleCheck = true;
                }
                attackingBishop = (1ULL << bishopBit);
                attackOnMainDiagonal = true;
                break;
            }
            whiteBishopCheck &= whiteBishopCheck -1;
        }
        while(whiteQueenCheck){// MAIN_DIAGONAL
            int queenBit = lsb(whiteQueenCheck);
            pieceMask = (1ULL << queenBit);
            if ((pieceMask & kingMainDiagonal) &&
                (BishopMovement(queenBit, position.whitePieces, position.blackPieces, true) & position.blackKing)){
                if (((attackingPawn != 0) + (attackingKnight != 0) + (attackingBishop != 0) + (attackingRook != 0) + (attackingQueen != 0)) == 2){
                    doubleCheck = true;
                }
                attackingQueen = (1ULL << queenBit);
                attackOnMainDiagonal = true;
                break;
            }
            whiteQueenCheck &= whiteQueenCheck -1;
        }
        whiteBishopCheck = position.whiteBishops;
        whiteQueenCheck = position.whiteQueens;
        while(whiteBishopCheck){// ANTI_DIAGONAL
            int bishopBit = lsb(whiteBishopCheck);
            pieceMask = (1ULL << bishopBit);
            if ((pieceMask & kingAntiDiagonal) &&
                (BishopMovement(bishopBit, position.whitePieces, position.blackPieces, true) & position.blackKing)){
                if (((attackingPawn != 0) + (attackingKnight != 0) + (attackingBishop != 0) + (attackingRook != 0) + (attackingQueen != 0)) == 2){
                    doubleCheck = true;
                }
                attackingBishop = (1ULL << bishopBit);
                attackOnAntiDiagonal = true;
                break;
            }
            whiteBishopCheck &= whiteBishopCheck -1;
        }
        while(whiteQueenCheck){// ANTI_DIAGONAL
            int queenBit = lsb(whiteQueenCheck);
            pieceMask = (1ULL << queenBit);
            if ((pieceMask & kingAntiDiagonal) &&
                (BishopMovement(queenBit, position.whitePieces, position.blackPieces, true) & position.blackKing)){
                if (((attackingPawn != 0) + (attackingKnight != 0) + (attackingBishop != 0) + (attackingRook != 0) + (attackingQueen != 0)) == 2){
                    doubleCheck = true;
                }
                attackingQueen = (1ULL << queenBit);
                attackOnAntiDiagonal = true;
                break;
            }
            whiteQueenCheck &= whiteQueenCheck -1;
        }

        if (doubleCheck){
            if ((KingMovement(blackKingBit, position.blackPieces, false, position)) != 0){
                return 0;
            }
            else{
                return 999;
            }
        }
        else{
            if (KingMovement(blackKingBit, position.blackPieces, false, position) != 0) return 0;
            Bitboard attackingPieceMask = 0;
            while(true){
                if (attackingPawn != 0){
                    attackingPieceMask = (1ULL << lsb(attackingPawn));
                    break;
                }
                if (attackingKnight != 0){
                    attackingPieceMask = (1ULL << lsb(attackingKnight));
                    break;
                }
                if (attackingBishop != 0){
                    attackingPieceMask = (1ULL << lsb(attackingBishop));
                    break;
                }
                if (attackingRook != 0){
                    attackingPieceMask = (1ULL << lsb(attackingRook));
                    break;
                }
                if (attackingQueen != 0){
                    attackingPieceMask = (1ULL << lsb(attackingQueen));
                    break;
                }
            }
            if (attackOnFile){
                Bitboard blackPawnsCheck = position.blackPawns;
                Bitboard blackKnightsCheck = position.blackKnights;
                Bitboard blackBishopsCheck = position.blackBishops;
                Bitboard blackRooksCheck = position.blackRooks;
                Bitboard blackQueensCheck = position.blackQueens;
                Bitboard blackPawnsCheckMoves = 0;
                Bitboard blackKnightsCheckMoves = 0;
                Bitboard blackBishopsCheckMoves = 0;
                Bitboard blackRooksCheckMoves = 0;
                Bitboard blackQueensCheckMoves = 0;
                Bitboard blackPawnsCheckAttacks = 0;
                Bitboard blackKnightsCheckAttacks = 0;
                Bitboard blackBishopsCheckAttacks = 0;
                Bitboard blackRooksCheckAttacks = 0;
                Bitboard blackQueensCheckAttacks = 0;
                while(blackPawnsCheck){
                    int pawnCheckBit = lsb(blackPawnsCheck);
                    blackPawnsCheckAttacks = BlackPawnAttacks(pawnCheckBit);
                    while(blackPawnsCheckAttacks){
                        int pawnBit = lsb(blackPawnsCheckAttacks);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if (pawnMask & attackingPieceMask){
                            return 0;
                        }
                        blackPawnsCheckAttacks &= blackPawnsCheckAttacks - 1;
                    }
                    blackPawnsCheck &= blackPawnsCheck - 1;
                }
                while (blackKnightsCheck) {
                    int knightCheckBit = lsb(blackKnightsCheck);
                    Bitboard blackKnightsCheckMoves = KnightMovement(knightCheckBit, position.blackPieces, true);
                    while (blackKnightsCheckMoves) {
                        int knightBit = lsb(blackKnightsCheckMoves);
                        Bitboard knightMask = (1ULL << knightBit);
                        if (knightMask & attackingPieceMask){
                            return 0;
                        }
                        if ((knightMask & kingFile) && ((knightMask & position.blackPieces) == 0) && ((knightMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(knightBit);
                            pair<int, int> src = BitToCords(knightCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackKnightsCheckMoves &= blackKnightsCheckMoves - 1;
                    }
                    blackKnightsCheck &= blackKnightsCheck - 1;
                }
                while (blackBishopsCheck) {
                    int bishopCheckBit = lsb(blackBishopsCheck);
                    Bitboard blackBishopsCheckMoves = BishopMovement(bishopCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackBishopsCheckMoves) {
                        int bishopBit = lsb(blackBishopsCheckMoves);
                        Bitboard bishopMask = (1ULL << bishopBit);
                        if (bishopMask & attackingPieceMask){
                            return 0;
                        }
                        if ((bishopMask & kingFile) && ((bishopMask & position.blackPieces) == 0) && ((bishopMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(bishopBit);
                            pair<int, int> src = BitToCords(bishopCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackBishopsCheckMoves &= blackBishopsCheckMoves - 1;
                    }
                    blackBishopsCheck &= blackBishopsCheck - 1;
                }
                while (blackRooksCheck) {
                    int rookCheckBit = lsb(blackRooksCheck);
                    Bitboard blackRooksCheckMoves = RookMovement(rookCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackRooksCheckMoves) {
                        int rookBit = lsb(blackRooksCheckMoves);
                        Bitboard rookMask = (1ULL << rookBit);
                        if (rookMask & attackingPieceMask){
                            return 0;
                        }
                        if ((rookMask & kingFile) && ((rookMask & position.blackPieces) == 0) && ((rookMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(rookBit);
                            pair<int, int> src = BitToCords(rookCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackRooksCheckMoves &= blackRooksCheckMoves - 1;
                    }
                    blackRooksCheck &= blackRooksCheck - 1;
                }
                while (blackQueensCheck) {
                    int queenCheckBit = lsb(blackQueensCheck);
                    Bitboard blackQueensCheckMoves = QueenMovement(queenCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackQueensCheckMoves) {
                        int queenBit = lsb(blackQueensCheckMoves);
                        Bitboard queenMask = (1ULL << queenBit);
                        if (queenMask & attackingPieceMask){
                            return 0;
                        }
                        if ((queenMask & kingFile) && ((queenMask & position.blackPieces) == 0) && ((queenMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(queenBit);
                            pair<int, int> src = BitToCords(queenCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackQueensCheckMoves &= blackQueensCheckMoves - 1;
                    }
                    blackQueensCheck &= blackQueensCheck - 1;
                }
            }
            if (attackOnRank){
                Bitboard blackPawnsCheck = position.blackPawns;
                Bitboard blackKnightsCheck = position.blackKnights;
                Bitboard blackBishopsCheck = position.blackBishops;
                Bitboard blackRooksCheck = position.blackRooks;
                Bitboard blackQueensCheck = position.blackQueens;
                Bitboard blackPawnsCheckMoves = 0;
                Bitboard blackKnightsCheckMoves = 0;
                Bitboard blackBishopsCheckMoves = 0;
                Bitboard blackRooksCheckMoves = 0;
                Bitboard blackQueensCheckMoves = 0;
                Bitboard blackPawnsCheckAttacks = 0;
                Bitboard blackKnightsCheckAttacks = 0;
                Bitboard blackBishopsCheckAttacks = 0;
                Bitboard blackRooksCheckAttacks = 0;
                Bitboard blackQueensCheckAttacks = 0;
                while(blackPawnsCheck){
                    int pawnCheckBit = lsb(blackPawnsCheck);
                    blackPawnsCheckAttacks = BlackPawnAttacks(pawnCheckBit);
                    while(blackPawnsCheckAttacks){
                        int pawnBit = lsb(blackPawnsCheckAttacks);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if (pawnMask & attackingPieceMask){
                            return 0;
                        }
                        blackPawnsCheckAttacks &= blackPawnsCheckAttacks - 1;
                    }
                    blackPawnsCheckMoves = BlackPawnMovement(pawnCheckBit, position.blackPieces, position.whitePieces, position);
                    while(blackPawnsCheckMoves){
                        int pawnBit = lsb(blackPawnsCheckMoves);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if ((pawnMask & kingRank) && ((pawnMask & position.blackPieces) == 0) && ((pawnMask & position.whitePieces) == 0)){
                            pair<int, int> cords = BitToCords(pawnBit);
                            pair<int, int> src = BitToCords(pawnCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackPawnsCheckMoves &= blackPawnsCheckMoves - 1;
                    }
                    blackPawnsCheck &= blackPawnsCheck - 1;
                }
                while (blackKnightsCheck) {
                    int knightCheckBit = lsb(blackKnightsCheck);
                    Bitboard blackKnightsCheckMoves = KnightMovement(knightCheckBit, position.blackPieces, true);
                    while (blackKnightsCheckMoves) {
                        int knightBit = lsb(blackKnightsCheckMoves);
                        Bitboard knightMask = (1ULL << knightBit);
                        if (knightMask & attackingPieceMask){
                            return 0;
                        }
                        if ((knightMask & kingRank) && ((knightMask & position.blackPieces) == 0) && ((knightMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(knightBit);
                            pair<int, int> src = BitToCords(knightCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackKnightsCheckMoves &= blackKnightsCheckMoves - 1;
                    }
                    blackKnightsCheck &= blackKnightsCheck - 1;
                }
                while (blackBishopsCheck) {
                    int bishopCheckBit = lsb(blackBishopsCheck);
                    Bitboard blackBishopsCheckMoves = BishopMovement(bishopCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackBishopsCheckMoves) {
                        int bishopBit = lsb(blackBishopsCheckMoves);
                        Bitboard bishopMask = (1ULL << bishopBit);
                        if (bishopMask & attackingPieceMask){
                            return 0;
                        }
                        if ((bishopMask & kingRank) && ((bishopMask & position.blackPieces) == 0) && ((bishopMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(bishopBit);
                            pair<int, int> src = BitToCords(bishopCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackBishopsCheckMoves &= blackBishopsCheckMoves - 1;
                    }
                    blackBishopsCheck &= blackBishopsCheck - 1;
                }
                while (blackRooksCheck) {
                    int rookCheckBit = lsb(blackRooksCheck);
                    Bitboard blackRooksCheckMoves = RookMovement(rookCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackRooksCheckMoves) {
                        int rookBit = lsb(blackRooksCheckMoves);
                        Bitboard rookMask = (1ULL << rookBit);
                        if (rookMask & attackingPieceMask){
                            return 0;
                        }
                        if ((rookMask & kingRank) && ((rookMask & position.blackPieces) == 0) && ((rookMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(rookBit);
                            pair<int, int> src = BitToCords(rookCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackRooksCheckMoves &= blackRooksCheckMoves - 1;
                    }
                    blackRooksCheck &= blackRooksCheck - 1;
                }
                while (blackQueensCheck) {
                    int queenCheckBit = lsb(blackQueensCheck);
                    Bitboard blackQueensCheckMoves = QueenMovement(queenCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackQueensCheckMoves) {
                        int queenBit = lsb(blackQueensCheckMoves);
                        Bitboard queenMask = (1ULL << queenBit);
                        if (queenMask & attackingPieceMask){
                            return 0;
                        }
                        if ((queenMask & kingRank) && ((queenMask & position.blackPieces) == 0) && ((queenMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(queenBit);
                            pair<int, int> src = BitToCords(queenCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackQueensCheckMoves &= blackQueensCheckMoves - 1;
                    }
                    blackQueensCheck &= blackQueensCheck - 1;
                }
            }
            if (attackOnMainDiagonal){
                Bitboard blackPawnsCheck = position.blackPawns;
                Bitboard blackKnightsCheck = position.blackKnights;
                Bitboard blackBishopsCheck = position.blackBishops;
                Bitboard blackRooksCheck = position.blackRooks;
                Bitboard blackQueensCheck = position.blackQueens;
                Bitboard blackPawnsCheckMoves = 0;
                Bitboard blackKnightsCheckMoves = 0;
                Bitboard blackBishopsCheckMoves = 0;
                Bitboard blackRooksCheckMoves = 0;
                Bitboard blackQueensCheckMoves = 0;
                Bitboard blackPawnsCheckAttacks = 0;
                Bitboard blackKnightsCheckAttacks = 0;
                Bitboard blackBishopsCheckAttacks = 0;
                Bitboard blackRooksCheckAttacks = 0;
                Bitboard blackQueensCheckAttacks = 0;
                while(blackPawnsCheck){
                    int pawnCheckBit = lsb(blackPawnsCheck);
                    blackPawnsCheckAttacks = BlackPawnAttacks(pawnCheckBit);
                    while(blackPawnsCheckAttacks){
                        int pawnBit = lsb(blackPawnsCheckAttacks);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if (pawnMask & attackingPieceMask){
                            return 0;
                        }
                        blackPawnsCheckAttacks &= blackPawnsCheckAttacks - 1;
                    }
                    blackPawnsCheckMoves = BlackPawnMovement(pawnCheckBit, position.blackPieces, position.whitePieces, position);
                    while(blackPawnsCheckMoves){
                        int pawnBit = lsb(blackPawnsCheckMoves);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if ((pawnMask & kingMainDiagonal) && ((pawnMask & position.blackPieces) == 0) && ((pawnMask & position.whitePieces) == 0)){
                            pair<int, int> cords = BitToCords(pawnBit);
                            pair<int, int> src = BitToCords(pawnCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackPawnsCheckMoves &= blackPawnsCheckMoves - 1;
                    }
                    blackPawnsCheck &= blackPawnsCheck - 1;
                }
                while (blackKnightsCheck) {
                    int knightCheckBit = lsb(blackKnightsCheck);
                    Bitboard blackKnightsCheckMoves = KnightMovement(knightCheckBit, position.blackPieces, true);
                    while (blackKnightsCheckMoves) {
                        int knightBit = lsb(blackKnightsCheckMoves);
                        Bitboard knightMask = (1ULL << knightBit);
                        if (knightMask & attackingPieceMask){
                            return 0;
                        }
                        if ((knightMask & kingMainDiagonal) && ((knightMask & position.blackPieces) == 0) && ((knightMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(knightBit);
                            pair<int, int> src = BitToCords(knightCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackKnightsCheckMoves &= blackKnightsCheckMoves - 1;
                    }
                    blackKnightsCheck &= blackKnightsCheck - 1;
                }
                while (blackBishopsCheck) {
                    int bishopCheckBit = lsb(blackBishopsCheck);
                    Bitboard blackBishopsCheckMoves = BishopMovement(bishopCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackBishopsCheckMoves) {
                        int bishopBit = lsb(blackBishopsCheckMoves);
                        Bitboard bishopMask = (1ULL << bishopBit);
                        if (bishopMask & attackingPieceMask){
                            return 0;
                        }
                        if ((bishopMask & kingMainDiagonal) && ((bishopMask & position.blackPieces) == 0) && ((bishopMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(bishopBit);
                            pair<int, int> src = BitToCords(bishopCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackBishopsCheckMoves &= blackBishopsCheckMoves - 1;
                    }
                    blackBishopsCheck &= blackBishopsCheck - 1;
                }
                while (blackRooksCheck) {
                    int rookCheckBit = lsb(blackRooksCheck);
                    Bitboard blackRooksCheckMoves = RookMovement(rookCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackRooksCheckMoves) {
                        int rookBit = lsb(blackRooksCheckMoves);
                        Bitboard rookMask = (1ULL << rookBit);
                        if (rookMask & attackingPieceMask){
                            return 0;
                        }
                        if ((rookMask & kingMainDiagonal) && ((rookMask & position.blackPieces) == 0) && ((rookMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(rookBit);
                            pair<int, int> src = BitToCords(rookCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackRooksCheckMoves &= blackRooksCheckMoves - 1;
                    }
                    blackRooksCheck &= blackRooksCheck - 1;
                }
                while (blackQueensCheck) {
                    int queenCheckBit = lsb(blackQueensCheck);
                    Bitboard blackQueensCheckMoves = QueenMovement(queenCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackQueensCheckMoves) {
                        int queenBit = lsb(blackQueensCheckMoves);
                        Bitboard queenMask = (1ULL << queenBit);
                        if (queenMask & attackingPieceMask){
                            return 0;
                        }
                        if ((queenMask & kingMainDiagonal) && ((queenMask & position.blackPieces) == 0) && ((queenMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(queenBit);
                            pair<int, int> src = BitToCords(queenCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackQueensCheckMoves &= blackQueensCheckMoves - 1;
                    }
                    blackQueensCheck &= blackQueensCheck - 1;
                }
            }
            if (attackOnAntiDiagonal){
                Bitboard blackPawnsCheck = position.blackPawns;
                Bitboard blackKnightsCheck = position.blackKnights;
                Bitboard blackBishopsCheck = position.blackBishops;
                Bitboard blackRooksCheck = position.blackRooks;
                Bitboard blackQueensCheck = position.blackQueens;
                Bitboard blackPawnsCheckMoves = 0;
                Bitboard blackKnightsCheckMoves = 0;
                Bitboard blackBishopsCheckMoves = 0;
                Bitboard blackRooksCheckMoves = 0;
                Bitboard blackQueensCheckMoves = 0;
                Bitboard blackPawnsCheckAttacks = 0;
                Bitboard blackKnightsCheckAttacks = 0;
                Bitboard blackBishopsCheckAttacks = 0;
                Bitboard blackRooksCheckAttacks = 0;
                Bitboard blackQueensCheckAttacks = 0;
                while(blackPawnsCheck){
                    int pawnCheckBit = lsb(blackPawnsCheck);
                    blackPawnsCheckAttacks = BlackPawnAttacks(pawnCheckBit);
                    while(blackPawnsCheckAttacks){
                        int pawnBit = lsb(blackPawnsCheckAttacks);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if (pawnMask & attackingPieceMask){
                            return 0;
                        }
                        blackPawnsCheckAttacks &= blackPawnsCheckAttacks - 1;
                    }
                    blackPawnsCheckMoves = BlackPawnMovement(pawnCheckBit, position.blackPieces, position.whitePieces, position);
                    while(blackPawnsCheckMoves){
                        int pawnBit = lsb(blackPawnsCheckMoves);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if ((pawnMask & kingAntiDiagonal) && ((pawnMask & position.blackPieces) == 0) && ((pawnMask & position.whitePieces) == 0)){
                            pair<int, int> cords = BitToCords(pawnBit);
                            pair<int, int> src = BitToCords(pawnCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackPawnsCheckMoves &= blackPawnsCheckMoves - 1;
                    }
                    blackPawnsCheck &= blackPawnsCheck - 1;
                }
                while (blackKnightsCheck) {
                    int knightCheckBit = lsb(blackKnightsCheck);
                    Bitboard blackKnightsCheckMoves = KnightMovement(knightCheckBit, position.blackPieces, true);
                    while (blackKnightsCheckMoves) {
                        int knightBit = lsb(blackKnightsCheckMoves);
                        Bitboard knightMask = (1ULL << knightBit);
                        if (knightMask & attackingPieceMask){
                            return 0;
                        }
                        if ((knightMask & kingAntiDiagonal) && ((knightMask & position.blackPieces) == 0) && ((knightMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(knightBit);
                            pair<int, int> src = BitToCords(knightCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackKnightsCheckMoves &= blackKnightsCheckMoves - 1;
                    }
                    blackKnightsCheck &= blackKnightsCheck - 1;
                }
                while (blackBishopsCheck) {
                    int bishopCheckBit = lsb(blackBishopsCheck);
                    Bitboard blackBishopsCheckMoves = BishopMovement(bishopCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackBishopsCheckMoves) {
                        int bishopBit = lsb(blackBishopsCheckMoves);
                        Bitboard bishopMask = (1ULL << bishopBit);
                        if (bishopMask & attackingPieceMask){
                            return 0;
                        }
                        if ((bishopMask & kingAntiDiagonal) && ((bishopMask & position.blackPieces) == 0) && ((bishopMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(bishopBit);
                            pair<int, int> src = BitToCords(bishopCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackBishopsCheckMoves &= blackBishopsCheckMoves - 1;
                    }
                    blackBishopsCheck &= blackBishopsCheck - 1;
                }
                while (blackRooksCheck) {
                    int rookCheckBit = lsb(blackRooksCheck);
                    Bitboard blackRooksCheckMoves = RookMovement(rookCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackRooksCheckMoves) {
                        int rookBit = lsb(blackRooksCheckMoves);
                        Bitboard rookMask = (1ULL << rookBit);
                        if (rookMask & attackingPieceMask){
                            return 0;
                        }
                        if ((rookMask & kingAntiDiagonal) && ((rookMask & position.blackPieces) == 0) && ((rookMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(rookBit);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                            }
                            else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackRooksCheckMoves &= blackRooksCheckMoves - 1;
                    }
                    blackRooksCheck &= blackRooksCheck - 1;
                }
                while (blackQueensCheck) {
                    int queenCheckBit = lsb(blackQueensCheck);
                    Bitboard blackQueensCheckMoves = QueenMovement(queenCheckBit, position.blackPieces, position.whitePieces, true);
                    while (blackQueensCheckMoves) {
                        int queenBit = lsb(blackQueensCheckMoves);
                        Bitboard queenMask = (1ULL << queenBit);
                        if (queenMask & attackingPieceMask){
                            return 0;
                        }
                        if ((queenMask & kingAntiDiagonal) && ((queenMask & position.blackPieces) == 0) && ((queenMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(queenBit);
                            pair<int, int> src = BitToCords(queenCheckBit);
                            DeletePiece(src.first, src.second, position.blackPieces);
                            SetPiece(cords.first, cords.second, position.blackPieces);
                            if (position.blackKing & WhiteDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.blackPieces);
                                SetPiece(src.first, src.second, position.blackPieces);
                                return 0;
                            }
                        }
                        blackQueensCheckMoves &= blackQueensCheckMoves - 1;
                    }
                    blackQueensCheck &= blackQueensCheck - 1;
                }
            }
        }
        return 999;
    }
    if (position.whiteKingInCheck){
        for (Bitboard diagonal:MAIN_DIAGONALS){
            if (diagonal & position.whiteKing){
                kingMainDiagonal |= diagonal;
            }
        }
        for (Bitboard diagonal:ANTI_DIAGONALS){
            if (diagonal & position.whiteKing){
                kingAntiDiagonal |= diagonal;
            }
        }
        for (Bitboard file:FILES){
            if (file & position.whiteKing){
                kingFile |= file;
            }
        }
        for (Bitboard rank:RANKS){
            if (rank & position.whiteKing){
                kingRank |= rank;
            }
        }

        Bitboard blackPawnCheck = position.blackPawns;
        while(blackPawnCheck){
            int pawnBit = lsb(blackPawnCheck);
            if ((abs((pawnBit % 8) - (whiteKingBit % 8)) == 1) &&
                (((pawnBit - whiteKingBit) == 7) ||
                 ((pawnBit - whiteKingBit) == 9))){
                attackingPawn |= (1ULL << pawnBit);
                break;
            }
            blackPawnCheck &= blackPawnCheck -1;
        }
        Bitboard blackKnightCheck = position.blackKnights;
        while(blackKnightCheck){
            int knightBit = lsb(blackKnightCheck);
            if ((abs((knightBit % 8) - (whiteKingBit % 8)) <= 2) &&
                (((knightBit - whiteKingBit) == -17) ||
                 ((knightBit - whiteKingBit) == -15) ||
                 ((knightBit - whiteKingBit) == -10) ||
                 ((knightBit - whiteKingBit) == -6) ||
                 ((knightBit - whiteKingBit) == 17) ||
                 ((knightBit - whiteKingBit) == 15) ||
                 ((knightBit - whiteKingBit) == 10) ||
                 ((knightBit - whiteKingBit) == 6))){
                attackingKnight |= (1ULL << knightBit);
                break;
            }
            blackKnightCheck &= blackKnightCheck -1;
        }
        Bitboard pieceMask = 0;
        Bitboard blackRookCheck = position.blackRooks;
        Bitboard blackQueenCheck = position.blackQueens;
        while(blackRookCheck){// FILE
            int rookBit = lsb(blackRookCheck);
            pieceMask = (1ULL << rookBit);
            if ((pieceMask & kingFile) &&
                (RookMovement(rookBit, position.blackPieces, position.whitePieces, true) & position.whiteKing)){
                if (((attackingPawn != 0) +
                     (attackingKnight != 0) +
                     (attackingBishop != 0) +
                     (attackingRook != 0) +
                     (attackingQueen != 0)) >= 2){
                    doubleCheck = true;
                }
                attackingRook = (1ULL << rookBit);
                attackOnFile = true;
                break;
            }
            blackRookCheck &= blackRookCheck -1;
        }
        while(blackQueenCheck){// FILE
            int queenBit = lsb(blackQueenCheck);
            pieceMask = (1ULL << queenBit);
            if ((pieceMask & kingFile) &&
                (RookMovement(queenBit, position.blackPieces, position.whitePieces, true) & position.whiteKing)){
                if (((attackingPawn != 0) +
                     (attackingKnight != 0) +
                     (attackingBishop != 0) +
                     (attackingRook != 0) +
                     (attackingQueen != 0)) >= 2){
                    doubleCheck = true;
                }
                attackingQueen = (1ULL << queenBit);
                attackOnFile = true;
                break;
            }
            blackQueenCheck &= blackQueenCheck -1;
        }
        blackRookCheck = position.blackRooks;
        blackQueenCheck = position.blackQueens;
        while(blackRookCheck){// RANK
            int rookBit = lsb(blackRookCheck);
            pieceMask = (1ULL << rookBit);
            if ((pieceMask & kingRank) &&
                (RookMovement(rookBit, position.blackPieces, position.whitePieces, true) & position.whiteKing)){
                if (((attackingPawn != 0) +
                     (attackingKnight != 0) +
                     (attackingBishop != 0) +
                     (attackingRook != 0) +
                     (attackingQueen != 0)) >= 2){
                    doubleCheck = true;
                }
                attackingRook = (1ULL << rookBit);
                attackOnRank = true;
                break;
            }
            blackRookCheck &= blackRookCheck -1;
        }
        while(blackQueenCheck){// RANK
            int queenBit = lsb(blackQueenCheck);
            pieceMask = (1ULL << queenBit);
            if ((pieceMask & kingRank) &&
                (RookMovement(queenBit, position.blackPieces, position.whitePieces, true) & position.whiteKing)){
                if (((attackingPawn != 0) +
                     (attackingKnight != 0) +
                     (attackingBishop != 0) +
                     (attackingRook != 0) +
                     (attackingQueen != 0)) == 2){
                    doubleCheck = true;
                }
                attackingQueen = (1ULL << queenBit);
                attackOnRank = true;
                break;
            }
            blackQueenCheck &= blackQueenCheck -1;
        }
        Bitboard blackBishopCheck = position.blackBishops;
        blackQueenCheck = position.blackQueens;
        while(blackBishopCheck){// MAIN_DIAGONAL
            int bishopBit = lsb(blackBishopCheck);
            pieceMask = (1ULL << bishopBit);
            if ((pieceMask & kingMainDiagonal) &&
                (BishopMovement(bishopBit, position.blackPieces, position.whitePieces, true) & position.whiteKing)){
                if (((attackingPawn != 0) +
                     (attackingKnight != 0) +
                     (attackingBishop != 0) +
                     (attackingRook != 0) +
                     (attackingQueen != 0)) >= 2){
                    doubleCheck = true;
                }
                attackingBishop = (1ULL << bishopBit);
                attackOnMainDiagonal = true;
                break;
            }
            blackBishopCheck &= blackBishopCheck -1;
        }
        while(blackQueenCheck){// MAIN_DIAGONAL
            int queenBit = lsb(blackQueenCheck);
            pieceMask = (1ULL << queenBit);
            if ((pieceMask & kingMainDiagonal) &&
                (BishopMovement(queenBit, position.blackPieces, position.whitePieces, true) & position.whiteKing)){
                if (((attackingPawn != 0) +
                     (attackingKnight != 0) +
                     (attackingBishop != 0) +
                     (attackingRook != 0) +
                     (attackingQueen != 0)) >= 2){
                    doubleCheck = true;
                }
                attackingQueen = (1ULL << queenBit);
                attackOnMainDiagonal = true;
                break;
            }
            blackQueenCheck &= blackQueenCheck -1;
        }
        blackBishopCheck = position.blackBishops;
        blackQueenCheck = position.blackQueens;
        while(blackBishopCheck){// ANTI_DIAGONAL
            int bishopBit = lsb(blackBishopCheck);
            pieceMask = (1ULL << bishopBit);
            if ((pieceMask & kingAntiDiagonal) &&
                (BishopMovement(bishopBit, position.blackPieces, position.whitePieces, true) & position.whiteKing)){
                if (((attackingPawn != 0) +
                     (attackingKnight != 0) +
                     (attackingBishop != 0) +
                     (attackingRook != 0) +
                     (attackingQueen != 0)) >= 2){
                    doubleCheck = true;
                }
                attackingBishop = (1ULL << bishopBit);
                attackOnAntiDiagonal = true;
                break;
            }
            blackBishopCheck &= blackBishopCheck -1;
        }
        while(blackQueenCheck){// ANTI_DIAGONAL
            int queenBit = lsb(blackQueenCheck);
            pieceMask = (1ULL << queenBit);
            if ((pieceMask & kingAntiDiagonal) &&
                (BishopMovement(queenBit, position.blackPieces, position.whitePieces, true) & position.whiteKing)){
                if (((attackingPawn != 0) +
                     (attackingKnight != 0) +
                     (attackingBishop != 0) +
                     (attackingRook != 0) +
                     (attackingQueen != 0)) >= 2){
                    doubleCheck = true;
                }
                attackingQueen = (1ULL << queenBit);
                attackOnAntiDiagonal = true;
                break;
            }
            blackQueenCheck &= blackQueenCheck -1;
        }

        if (doubleCheck){
            if ((KingMovement(whiteKingBit, position.whitePieces, true, position)) != 0){
                return 0;
            }
            else{
                return -999;
            }
        }
        else{
            Bitboard attackingPieceMask = 0;
            while(true){
                if (attackingPawn != 0){
                    attackingPieceMask = (1ULL << lsb(attackingPawn));
                    break;
                }
                if (attackingKnight != 0){
                    attackingPieceMask = (1ULL << lsb(attackingKnight));
                    break;
                }
                if (attackingBishop != 0){
                    attackingPieceMask = (1ULL << lsb(attackingBishop));
                    break;
                }
                if (attackingRook != 0){
                    attackingPieceMask = (1ULL << lsb(attackingRook));
                    break;
                }
                if (attackingQueen != 0){
                    attackingPieceMask = (1ULL << lsb(attackingQueen));
                    break;
                }
            }
            if (attackOnFile){
                Bitboard whitePawnsCheck = position.whitePawns;
                Bitboard whiteKnightsCheck = position.whiteKnights;
                Bitboard whiteBishopsCheck = position.whiteBishops;
                Bitboard whiteRooksCheck = position.whiteRooks;
                Bitboard whiteQueensCheck = position.whiteQueens;
                Bitboard whitePawnsCheckMoves = 0;
                Bitboard whiteKnightsCheckMoves = 0;
                Bitboard whiteBishopsCheckMoves = 0;
                Bitboard whiteRooksCheckMoves = 0;
                Bitboard whiteQueensCheckMoves = 0;
                Bitboard whitePawnsCheckAttacks = 0;
                Bitboard whiteKnightsCheckAttacks = 0;
                Bitboard whiteBishopsCheckAttacks = 0;
                Bitboard whiteRooksCheckAttacks = 0;
                Bitboard whiteQueensCheckAttacks = 0;
                while(whitePawnsCheck){
                    int pawnCheckBit = lsb(whitePawnsCheck);
                    whitePawnsCheckAttacks = WhitePawnAttacks(pawnCheckBit);
                    while(whitePawnsCheckAttacks){
                        int pawnBit = lsb(whitePawnsCheckAttacks);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if (pawnMask & attackingPieceMask){
                            return 0;
                        }
                        whitePawnsCheckAttacks &= whitePawnsCheckAttacks - 1;
                    }
                    whitePawnsCheckMoves = WhitePawnMovement(pawnCheckBit, position.blackPieces, position.whitePieces, position);
                    while(whitePawnsCheckMoves){
                        int pawnBit = lsb(whitePawnsCheckMoves);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if ((pawnMask & kingFile) && ((pawnMask & position.whitePieces) == 0)){
                            pair<int, int> cords = BitToCords(pawnBit);
                            pair<int, int> src = BitToCords(pawnCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whitePawnsCheckMoves &= whitePawnsCheckMoves - 1;
                    }
                    whitePawnsCheck &= whitePawnsCheck - 1;
                }
                while (whiteKnightsCheck) {
                    int knightCheckBit = lsb(whiteKnightsCheck);
                    Bitboard whiteKnightsCheckMoves = KnightMovement(knightCheckBit, position.whitePieces, true);
                    while (whiteKnightsCheckMoves) {
                        int knightBit = lsb(whiteKnightsCheckMoves);
                        Bitboard knightMask = (1ULL << knightBit);
                        if (knightMask & attackingPieceMask){
                            return 0;
                        }
                        if ((knightMask & kingFile) && ((knightMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(knightBit);
                            pair<int, int> src = BitToCords(knightCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteKnightsCheckMoves &= whiteKnightsCheckMoves - 1;
                    }
                    whiteKnightsCheck &= whiteKnightsCheck - 1;
                }
                while (whiteBishopsCheck) {
                    int bishopCheckBit = lsb(whiteBishopsCheck);
                    Bitboard whiteBishopsCheckMoves = BishopMovement(bishopCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteBishopsCheckMoves) {
                        int bishopBit = lsb(whiteBishopsCheckMoves);
                        Bitboard bishopMask = (1ULL << bishopBit);
                        if (bishopMask & attackingPieceMask){
                            return 0;
                        }
                        if ((bishopMask & kingFile) && ((bishopMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(bishopBit);
                            pair<int, int> src = BitToCords(bishopCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteBishopsCheckMoves &= whiteBishopsCheckMoves - 1;
                    }
                    whiteBishopsCheck &= whiteBishopsCheck - 1;
                }
                while (whiteRooksCheck) {
                    int rookCheckBit = lsb(whiteRooksCheck);
                    Bitboard whiteRooksCheckMoves = RookMovement(rookCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteRooksCheckMoves) {
                        int rookBit = lsb(whiteRooksCheckMoves);
                        Bitboard rookMask = (1ULL << rookBit);
                        if (rookMask & attackingPieceMask){
                            return 0;
                        }
                        if ((rookMask & kingFile) && ((rookMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(rookBit);
                            pair<int, int> src = BitToCords(rookCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteRooksCheckMoves &= whiteRooksCheckMoves - 1;
                    }
                    whiteRooksCheck &= whiteRooksCheck - 1;
                }
                while (whiteQueensCheck) {
                    int queenCheckBit = lsb(whiteQueensCheck);
                    Bitboard whiteQueensCheckMoves = QueenMovement(queenCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteQueensCheckMoves) {
                        int queenBit = lsb(whiteQueensCheckMoves);
                        Bitboard queenMask = (1ULL << queenBit);
                        if (queenMask & attackingPieceMask){
                            return 0;
                        }
                        if ((queenMask & kingFile) && ((queenMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(queenBit);
                            pair<int, int> src = BitToCords(queenCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteQueensCheckMoves &= whiteQueensCheckMoves - 1;
                    }
                    whiteQueensCheck &= whiteQueensCheck - 1;
                }
            }
            if (attackOnRank){
                Bitboard whitePawnsCheck = position.whitePawns;
                Bitboard whiteKnightsCheck = position.whiteKnights;
                Bitboard whiteBishopsCheck = position.whiteBishops;
                Bitboard whiteRooksCheck = position.whiteRooks;
                Bitboard whiteQueensCheck = position.whiteQueens;
                Bitboard whitePawnsCheckMoves = 0;
                Bitboard whiteKnightsCheckMoves = 0;
                Bitboard whiteBishopsCheckMoves = 0;
                Bitboard whiteRooksCheckMoves = 0;
                Bitboard whiteQueensCheckMoves = 0;
                Bitboard whitePawnsCheckAttacks = 0;
                Bitboard whiteKnightsCheckAttacks = 0;
                Bitboard whiteBishopsCheckAttacks = 0;
                Bitboard whiteRooksCheckAttacks = 0;
                Bitboard whiteQueensCheckAttacks = 0;
                while(whitePawnsCheck){
                    int pawnCheckBit = lsb(whitePawnsCheck);
                    whitePawnsCheckAttacks = WhitePawnAttacks(pawnCheckBit);
                    while(whitePawnsCheckAttacks){
                        int pawnBit = lsb(whitePawnsCheckAttacks);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if (pawnMask & attackingPieceMask){
                            return 0;
                        }
                        whitePawnsCheckAttacks &= whitePawnsCheckAttacks - 1;
                    }
                    whitePawnsCheckMoves = WhitePawnMovement(pawnCheckBit, position.blackPieces, position.whitePieces, position);
                    while(whitePawnsCheckMoves){
                        int pawnBit = lsb(whitePawnsCheckMoves);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if ((pawnMask & kingRank) && ((pawnMask & position.whitePieces) == 0)){
                            pair<int, int> cords = BitToCords(pawnBit);
                            pair<int, int> src = BitToCords(pawnCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whitePawnsCheckMoves &= whitePawnsCheckMoves - 1;
                    }
                    whitePawnsCheck &= whitePawnsCheck - 1;
                }
                while (whiteKnightsCheck) {
                    int knightCheckBit = lsb(whiteKnightsCheck);
                    Bitboard whiteKnightsCheckMoves = KnightMovement(knightCheckBit, position.whitePieces, true);
                    while (whiteKnightsCheckMoves) {
                        int knightBit = lsb(whiteKnightsCheckMoves);
                        Bitboard knightMask = (1ULL << knightBit);
                        if (knightMask & attackingPieceMask){
                            return 0;
                        }
                        if ((knightMask & kingRank) && ((knightMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(knightBit);
                            pair<int, int> src = BitToCords(knightCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteKnightsCheckMoves &= whiteKnightsCheckMoves - 1;
                    }
                    whiteKnightsCheck &= whiteKnightsCheck - 1;
                }
                while (whiteBishopsCheck) {
                    int bishopCheckBit = lsb(whiteBishopsCheck);
                    Bitboard whiteBishopsCheckMoves = BishopMovement(bishopCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteBishopsCheckMoves) {
                        int bishopBit = lsb(whiteBishopsCheckMoves);
                        Bitboard bishopMask = (1ULL << bishopBit);
                        if (bishopMask & attackingPieceMask){
                            return 0;
                        }
                        if ((bishopMask & kingRank) && ((bishopMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(bishopBit);
                            pair<int, int> src = BitToCords(bishopCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteBishopsCheckMoves &= whiteBishopsCheckMoves - 1;
                    }
                    whiteBishopsCheck &= whiteBishopsCheck - 1;
                }
                while (whiteRooksCheck) {
                    int rookCheckBit = lsb(whiteRooksCheck);
                    Bitboard whiteRooksCheckMoves = RookMovement(rookCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteRooksCheckMoves) {
                        int rookBit = lsb(whiteRooksCheckMoves);
                        Bitboard rookMask = (1ULL << rookBit);
                        if (rookMask & attackingPieceMask){
                            return 0;
                        }
                        if ((rookMask & kingRank) && ((rookMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(rookBit);
                            pair<int, int> src = BitToCords(rookCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteRooksCheckMoves &= whiteRooksCheckMoves - 1;
                    }
                    whiteRooksCheck &= whiteRooksCheck - 1;
                }
                while (whiteQueensCheck) {
                    int queenCheckBit = lsb(whiteQueensCheck);
                    Bitboard whiteQueensCheckMoves = QueenMovement(queenCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteQueensCheckMoves) {
                        int queenBit = lsb(whiteQueensCheckMoves);
                        Bitboard queenMask = (1ULL << queenBit);
                        if (queenMask & attackingPieceMask){
                            return 0;
                        }
                        if ((queenMask & kingRank) && ((queenMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(queenBit);
                            pair<int, int> src = BitToCords(queenCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteQueensCheckMoves &= whiteQueensCheckMoves - 1;
                    }
                    whiteQueensCheck &= whiteQueensCheck - 1;
                }
            }
            if (attackOnMainDiagonal){
                Bitboard whitePawnsCheck = position.whitePawns;
                Bitboard whiteKnightsCheck = position.whiteKnights;
                Bitboard whiteBishopsCheck = position.whiteBishops;
                Bitboard whiteRooksCheck = position.whiteRooks;
                Bitboard whiteQueensCheck = position.whiteQueens;
                Bitboard whitePawnsCheckMoves = 0;
                Bitboard whiteKnightsCheckMoves = 0;
                Bitboard whiteBishopsCheckMoves = 0;
                Bitboard whiteRooksCheckMoves = 0;
                Bitboard whiteQueensCheckMoves = 0;
                Bitboard whitePawnsCheckAttacks = 0;
                Bitboard whiteKnightsCheckAttacks = 0;
                Bitboard whiteBishopsCheckAttacks = 0;
                Bitboard whiteRooksCheckAttacks = 0;
                Bitboard whiteQueensCheckAttacks = 0;
                while(whitePawnsCheck){
                    int pawnCheckBit = lsb(whitePawnsCheck);
                    whitePawnsCheckAttacks = WhitePawnAttacks(pawnCheckBit);
                    while(whitePawnsCheckAttacks){
                        int pawnBit = lsb(whitePawnsCheckAttacks);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if (pawnMask & attackingPieceMask){
                            return 0;
                        }
                        whitePawnsCheckAttacks &= whitePawnsCheckAttacks - 1;
                    }
                    whitePawnsCheckMoves = WhitePawnMovement(pawnCheckBit, position.blackPieces, position.whitePieces, position);
                    while(whitePawnsCheckMoves){
                        int pawnBit = lsb(whitePawnsCheckMoves);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if ((pawnMask & kingMainDiagonal) && ((pawnMask & position.whitePieces) == 0)){
                            pair<int, int> cords = BitToCords(pawnBit);
                            pair<int, int> src = BitToCords(pawnCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whitePawnsCheckMoves &= whitePawnsCheckMoves - 1;
                    }
                    whitePawnsCheck &= whitePawnsCheck - 1;
                }
                while (whiteKnightsCheck) {
                    int knightCheckBit = lsb(whiteKnightsCheck);
                    Bitboard whiteKnightsCheckMoves = KnightMovement(knightCheckBit, position.whitePieces, true);
                    while (whiteKnightsCheckMoves) {
                        int knightBit = lsb(whiteKnightsCheckMoves);
                        Bitboard knightMask = (1ULL << knightBit);
                        if (knightMask & attackingPieceMask){
                            return 0;
                        }
                        if ((knightMask & kingMainDiagonal) && ((knightMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(knightBit);
                            pair<int, int> src = BitToCords(knightCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteKnightsCheckMoves &= whiteKnightsCheckMoves - 1;
                    }
                    whiteKnightsCheck &= whiteKnightsCheck - 1;
                }
                while (whiteBishopsCheck) {
                    int bishopCheckBit = lsb(whiteBishopsCheck);
                    Bitboard whiteBishopsCheckMoves = BishopMovement(bishopCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteBishopsCheckMoves) {
                        int bishopBit = lsb(whiteBishopsCheckMoves);
                        Bitboard bishopMask = (1ULL << bishopBit);
                        if (bishopMask & attackingPieceMask){
                            return 0;
                        }
                        if ((bishopMask & kingMainDiagonal) && ((bishopMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(bishopBit);
                            pair<int, int> src = BitToCords(bishopCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteBishopsCheckMoves &= whiteBishopsCheckMoves - 1;
                    }
                    whiteBishopsCheck &= whiteBishopsCheck - 1;
                }
                while (whiteRooksCheck) {
                    int rookCheckBit = lsb(whiteRooksCheck);
                    Bitboard whiteRooksCheckMoves = RookMovement(rookCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteRooksCheckMoves) {
                        int rookBit = lsb(whiteRooksCheckMoves);
                        Bitboard rookMask = (1ULL << rookBit);
                        if (rookMask & attackingPieceMask){
                            return 0;
                        }
                        if ((rookMask & kingMainDiagonal) && ((rookMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(rookBit);
                            pair<int, int> src = BitToCords(rookCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteRooksCheckMoves &= whiteRooksCheckMoves - 1;
                    }
                    whiteRooksCheck &= whiteRooksCheck - 1;
                }
                while (whiteQueensCheck) {
                    int queenCheckBit = lsb(whiteQueensCheck);
                    Bitboard whiteQueensCheckMoves = QueenMovement(queenCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteQueensCheckMoves) {
                        int queenBit = lsb(whiteQueensCheckMoves);
                        Bitboard queenMask = (1ULL << queenBit);
                        if (queenMask & attackingPieceMask){
                            return 0;
                        }
                        if ((queenMask & kingMainDiagonal) && ((queenMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(queenBit);
                            pair<int, int> src = BitToCords(queenCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteQueensCheckMoves &= whiteQueensCheckMoves - 1;
                    }
                    whiteQueensCheck &= whiteQueensCheck - 1;
                }
            }
            if (attackOnAntiDiagonal){
                Bitboard whitePawnsCheck = position.whitePawns;
                Bitboard whiteKnightsCheck = position.whiteKnights;
                Bitboard whiteBishopsCheck = position.whiteBishops;
                Bitboard whiteRooksCheck = position.whiteRooks;
                Bitboard whiteQueensCheck = position.whiteQueens;
                Bitboard whitePawnsCheckMoves = 0;
                Bitboard whiteKnightsCheckMoves = 0;
                Bitboard whiteBishopsCheckMoves = 0;
                Bitboard whiteRooksCheckMoves = 0;
                Bitboard whiteQueensCheckMoves = 0;
                Bitboard whitePawnsCheckAttacks = 0;
                Bitboard whiteKnightsCheckAttacks = 0;
                Bitboard whiteBishopsCheckAttacks = 0;
                Bitboard whiteRooksCheckAttacks = 0;
                Bitboard whiteQueensCheckAttacks = 0;
                while(whitePawnsCheck){
                    int pawnCheckBit = lsb(whitePawnsCheck);
                    whitePawnsCheckAttacks = WhitePawnAttacks(pawnCheckBit);
                    while(whitePawnsCheckAttacks){
                        int pawnBit = lsb(whitePawnsCheckAttacks);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if (pawnMask & attackingPieceMask){
                            return 0;
                        }
                        whitePawnsCheckAttacks &= whitePawnsCheckAttacks - 1;
                    }
                    whitePawnsCheckMoves = WhitePawnMovement(pawnCheckBit, position.blackPieces, position.whitePieces, position);
                    while(whitePawnsCheckMoves){
                        int pawnBit = lsb(whitePawnsCheckMoves);
                        Bitboard pawnMask = (1ULL << pawnBit);
                        if ((pawnMask & kingAntiDiagonal) && ((pawnMask & position.whitePieces) == 0)){
                            pair<int, int> cords = BitToCords(pawnBit);
                            pair<int, int> src = BitToCords(pawnCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whitePawnsCheckMoves &= whitePawnsCheckMoves - 1;
                    }
                    whitePawnsCheck &= whitePawnsCheck - 1;
                }
                while (whiteKnightsCheck) {
                    int knightCheckBit = lsb(whiteKnightsCheck);
                    Bitboard whiteKnightsCheckMoves = KnightMovement(knightCheckBit, position.whitePieces, true);
                    while (whiteKnightsCheckMoves) {
                        int knightBit = lsb(whiteKnightsCheckMoves);
                        Bitboard knightMask = (1ULL << knightBit);
                        if (knightMask & attackingPieceMask){
                            return 0;
                        }
                        if ((knightMask & kingAntiDiagonal) && ((knightMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(knightBit);
                            pair<int, int> src = BitToCords(knightCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteKnightsCheckMoves &= whiteKnightsCheckMoves - 1;
                    }
                    whiteKnightsCheck &= whiteKnightsCheck - 1;
                }
                while (whiteBishopsCheck) {
                    int bishopCheckBit = lsb(whiteBishopsCheck);
                    Bitboard whiteBishopsCheckMoves = BishopMovement(bishopCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteBishopsCheckMoves) {
                        int bishopBit = lsb(whiteBishopsCheckMoves);
                        Bitboard bishopMask = (1ULL << bishopBit);
                        if (bishopMask & attackingPieceMask){
                            return 0;
                        }
                        if ((bishopMask & kingAntiDiagonal) && ((bishopMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(bishopBit);
                            pair<int, int> src = BitToCords(bishopCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteBishopsCheckMoves &= whiteBishopsCheckMoves - 1;
                    }
                    whiteBishopsCheck &= whiteBishopsCheck - 1;
                }
                while (whiteRooksCheck) {
                    int rookCheckBit = lsb(whiteRooksCheck);
                    Bitboard whiteRooksCheckMoves = RookMovement(rookCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteRooksCheckMoves) {
                        int rookBit = lsb(whiteRooksCheckMoves);
                        Bitboard rookMask = (1ULL << rookBit);
                        if (rookMask & attackingPieceMask){
                            return 0;
                        }
                        if ((rookMask & kingAntiDiagonal) && ((rookMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(rookBit);
                            pair<int, int> src = BitToCords(rookCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteRooksCheckMoves &= whiteRooksCheckMoves - 1;
                    }
                    whiteRooksCheck &= whiteRooksCheck - 1;
                }
                while (whiteQueensCheck) {
                    int queenCheckBit = lsb(whiteQueensCheck);
                    Bitboard whiteQueensCheckMoves = QueenMovement(queenCheckBit, position.whitePieces, position.blackPieces, true);
                    while (whiteQueensCheckMoves) {
                        int queenBit = lsb(whiteQueensCheckMoves);
                        Bitboard queenMask = (1ULL << queenBit);
                        if (queenMask & attackingPieceMask){
                            return 0;
                        }
                        if ((queenMask & kingAntiDiagonal) && ((queenMask & position.whitePieces) == 0)) {
                            pair<int, int> cords = BitToCords(queenBit);
                            pair<int, int> src = BitToCords(queenCheckBit);
                            DeletePiece(src.first, src.second, position.whitePieces);
                            SetPiece(cords.first, cords.second, position.whitePieces);
                            if (position.whiteKing & BlackDangerMask(position)) {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                            } else {
                                DeletePiece(cords.first, cords.second, position.whitePieces);
                                SetPiece(src.first, src.second, position.whitePieces);
                                return 0;
                            }
                        }
                        whiteQueensCheckMoves &= whiteQueensCheckMoves - 1;
                    }
                    whiteQueensCheck &= whiteQueensCheck - 1;
                }
            }
        }
        return -999;
    }
    return 0;
}


float GetEval(Position& position){
    float result = 0;
    Bitboard blackPawnsCheck = position.blackPawns;
    Bitboard blackKnightsCheck = position.blackKnights;
    Bitboard blackBishopsCheck = position.blackBishops;
    Bitboard blackRooksCheck = position.blackRooks;
    Bitboard blackQueensCheck = position.blackQueens;
    Bitboard whitePawnsCheck = position.whitePawns;
    Bitboard whiteKnightsCheck = position.whiteKnights;
    Bitboard whiteBishopsCheck = position.whiteBishops;
    Bitboard whiteRooksCheck = position.whiteRooks;
    Bitboard whiteQueensCheck = position.whiteQueens;
    int pieceBit;
    Bitboard dangerMask = 0;
    Bitboard dangerBit;
    Bitboard dangerMaskBit = 0;
    int mateCondition = MateCondition(position);

    if(mateCondition != 0) return mateCondition;
    if(position.movesForDraw >= 100) return 0;

    while(whitePawnsCheck){
        pieceBit = lsb(whitePawnsCheck);
        if(pieceBit < 16){
        result += 1;
        }
        else{
            if(pieceBit < 24){
                result += 1.2;
            }
            else{
                if(pieceBit < 40){
                    result += 1.5;
                }
                else{
                    if(pieceBit < 48){
                        result += 2.0;
                    }
                    else{
                        result += 2.5;
                    }
                }
            }
        }
        whitePawnsCheck &= whitePawnsCheck -1;
    }
    while(whiteKnightsCheck){
        pieceBit = lsb(whiteKnightsCheck);
        result += 3;
        dangerMask = KnightMovement(pieceBit, position.whitePieces, false);
        while(dangerMask){
            dangerBit = lsb(dangerMask);
            dangerMaskBit = (1ULL << dangerBit);
            if (dangerMaskBit & CENTER_SMALL){
                result += 0.4;
            }
            else{
                if (dangerMaskBit & CENTER_LARGE){
                    result += 0.2;
                }
                    else{
                    result += 0.1;
                }
            }
            dangerMask &= dangerMask - 1;
        }
        whiteKnightsCheck &= whiteKnightsCheck - 1;
    }
    while(whiteBishopsCheck){
        pieceBit = lsb(whiteBishopsCheck);
        result += 3;
        dangerMask = BishopMovement(pieceBit, position.whitePieces, position.blackPieces, false);
        while(dangerMask){
            dangerBit = lsb(dangerMask);
            dangerMaskBit = (1ULL << dangerBit);
            if (dangerMaskBit & CENTER_SMALL){
                result += 0.4;
            }
            else{
                if (dangerMaskBit & CENTER_LARGE){
                    result += 0.2;
                }
                else{
                    result += 0.1;
                }
            }
            dangerMask &= dangerMask - 1;
        }
        whiteBishopsCheck &= whiteBishopsCheck - 1;
    }
    while(whiteRooksCheck){
        pieceBit = lsb(whiteRooksCheck);
        result += 5;
        dangerMask = RookMovement(pieceBit, position.whitePieces, position.blackPieces, false);
        while(dangerMask){
            dangerBit = lsb(dangerMask);
            dangerMaskBit = (1ULL << dangerBit);
            if (dangerMaskBit & CENTER_SMALL){
                result += 0.4;
            }
            else{
                if (dangerMaskBit & CENTER_LARGE){
                    result += 0.2;
                }
                else{
                    result += 0.1;
                }
            }
            dangerMask &= dangerMask - 1;
        }
        whiteRooksCheck &= whiteRooksCheck - 1;
    }
    while(whiteQueensCheck){
        pieceBit = lsb(whiteQueensCheck);
        result += 9;
        dangerMask = QueenMovement(pieceBit, position.whitePieces, position.blackPieces, false);
        while(dangerMask){
            dangerBit = lsb(dangerMask);
            dangerMaskBit = (1ULL << dangerBit);
            if (dangerMaskBit & CENTER_SMALL){
                result += 0.4;
            }
            else{
                if (dangerMaskBit & CENTER_LARGE){
                    result += 0.2;
                }
                else{
                    result += 0.1;
                }
            }
            dangerMask &= dangerMask - 1;
        }
        whiteQueensCheck &= whiteQueensCheck - 1;
    }

    while(blackPawnsCheck){
        pieceBit = lsb(blackPawnsCheck);
        if(pieceBit > 40){
            result -= 1;
        }
        else{
            if(pieceBit > 32){
                result -= 1.2;
            }
            else{
                if(pieceBit > 24){
                    result -= 1.5;
                }
                else{
                    if(pieceBit > 16){
                        result -= 2.0;
                    }
                    else{
                        result -= 2.5;
                    }
                }
            }
        }
        blackPawnsCheck &= blackPawnsCheck -1;
    }
    while(blackKnightsCheck){
        pieceBit = lsb(blackKnightsCheck);
        result -= 3;
        dangerMask = KnightMovement(pieceBit, position.blackPieces, false);
        while(dangerMask){
            dangerBit = lsb(dangerMask);
            dangerMaskBit = (1ULL << dangerBit);
            if (dangerMaskBit & CENTER_SMALL){
                result -= 0.4;
            }
            else{
                if (dangerMaskBit & CENTER_LARGE){
                    result -= 0.2;
                }
                else{
                    result -= 0.1;
                }
            }
            dangerMask &= dangerMask - 1;
        }
        blackKnightsCheck &= blackKnightsCheck - 1;
    }
    while(blackBishopsCheck){
        pieceBit = lsb(blackBishopsCheck);
        result -= 3;
        dangerMask = BishopMovement(pieceBit, position.blackPieces, position.whitePieces, false);
        while(dangerMask){
            dangerBit = lsb(dangerMask);
            dangerMaskBit = (1ULL << dangerBit);
            if (dangerMaskBit & CENTER_SMALL){
                result -= 0.4;
            }
            else{
                if (dangerMaskBit & CENTER_LARGE){
                    result -= 0.2;
                }
                else{
                    result -= 0.1;
                }
            }
            dangerMask &= dangerMask - 1;
        }
        blackBishopsCheck &= blackBishopsCheck - 1;
    }
    while(blackRooksCheck){
        pieceBit = lsb(blackRooksCheck);
        result -= 5;
        dangerMask = RookMovement(pieceBit, position.blackPieces, position.whitePieces, false);
        while(dangerMask){
            dangerBit = lsb(dangerMask);
            dangerMaskBit = (1ULL << dangerBit);
            if (dangerMaskBit & CENTER_SMALL){
                result -= 0.4;
            }
            else{
                if (dangerMaskBit & CENTER_LARGE){
                    result -= 0.2;
                }
                else{
                    result -= 0.1;
                }
            }
            dangerMask &= dangerMask - 1;
        }
        blackRooksCheck &= blackRooksCheck - 1;
    }
    while(blackQueensCheck){
        pieceBit = lsb(blackQueensCheck);
        result -= 9;
        dangerMask = QueenMovement(pieceBit, position.blackPieces, position.whitePieces, false);
        while(dangerMask){
            dangerBit = lsb(dangerMask);
            dangerMaskBit = (1ULL << dangerBit);
            if (dangerMaskBit & CENTER_SMALL){
                result -= 0.4;
            }
            else{
                if (dangerMaskBit & CENTER_LARGE){
                    result -= 0.2;
                }
                else{
                    result -= 0.1;
                }
            }
            dangerMask &= dangerMask - 1;
        }
        blackQueensCheck &= blackQueensCheck - 1;
    }

    return result;
}

void GenerateLegalMoves(Position& position) {
    position.moveOrder.clear();
    bool white = position.isWhitesMove;
    auto removeOwnPiece = [&](int bit, bool whiteSide, PieceKind kind) {
        Bitboard mask = 1ULL << bit;
        if (whiteSide) {
            position.whitePieces &= ~mask;
            switch (kind) {
            case PieceKind::Pawn: position.whitePawns &= ~mask; break;
            case PieceKind::Knight: position.whiteKnights &= ~mask; break;
            case PieceKind::Bishop: position.whiteBishops &= ~mask; break;
            case PieceKind::Rook: position.whiteRooks &= ~mask; break;
            case PieceKind::Queen: position.whiteQueens &= ~mask; break;
            case PieceKind::King: position.whiteKing &= ~mask; break;
            }
        } else {
            position.blackPieces &= ~mask;
            switch (kind) {
            case PieceKind::Pawn: position.blackPawns &= ~mask; break;
            case PieceKind::Knight: position.blackKnights &= ~mask; break;
            case PieceKind::Bishop: position.blackBishops &= ~mask; break;
            case PieceKind::Rook: position.blackRooks &= ~mask; break;
            case PieceKind::Queen: position.blackQueens &= ~mask; break;
            case PieceKind::King: position.blackKing &= ~mask; break;
            }
        }
    };
    auto addOwnPiece = [&](int bit, bool whiteSide, PieceKind kind) {
        Bitboard mask = 1ULL << bit;
        if (whiteSide) {
            position.whitePieces |= mask;
            switch (kind) {
            case PieceKind::Pawn: position.whitePawns |= mask; break;
            case PieceKind::Knight: position.whiteKnights |= mask; break;
            case PieceKind::Bishop: position.whiteBishops |= mask; break;
            case PieceKind::Rook: position.whiteRooks |= mask; break;
            case PieceKind::Queen: position.whiteQueens |= mask; break;
            case PieceKind::King: position.whiteKing |= mask; break;
            }
        } else {
            position.blackPieces |= mask;
            switch (kind) {
            case PieceKind::Pawn: position.blackPawns |= mask; break;
            case PieceKind::Knight: position.blackKnights |= mask; break;
            case PieceKind::Bishop: position.blackBishops |= mask; break;
            case PieceKind::Rook: position.blackRooks |= mask; break;
            case PieceKind::Queen: position.blackQueens |= mask; break;
            case PieceKind::King: position.blackKing |= mask; break;
            }
        }
    };
    auto isSquareAttacked = [&](int square, bool byWhite) {
        Bitboard danger = byWhite ? WhiteDangerMask(position) : BlackDangerMask(position);
        int kingBit = byWhite ? lsb(position.whiteKing)
                              : lsb(position.blackKing);
        for (int move : possibleKingMoves) {
            int target = kingBit + move;
            if (target >= 0 && target < 64 &&
                abs((kingBit % 8) - (target % 8)) < 2)
                danger |= 1ULL << target;
        }
        return (danger & (1ULL << square)) != 0;
    };
    auto tryMove = [&](int from, int to, PieceKind kind) {
        bool isCapture = white ? ((position.blackPieces & (1ULL << to)) | (position.blackEnPassant & (1ULL << to))) != 0
                               : ((position.whitePieces & (1ULL << to)) | (position.whiteEnPassant & (1ULL << to))) != 0;
        PieceKind capturedKind = PieceKind::Pawn;
        if (isCapture) {
            if (white) {
                if ((position.blackPawns & (1ULL << to)) | (position.blackEnPassant & (1ULL << to))) capturedKind = PieceKind::Pawn;
                else if (position.blackKnights & (1ULL << to)) capturedKind = PieceKind::Knight;
                else if (position.blackBishops & (1ULL << to)) capturedKind = PieceKind::Bishop;
                else if (position.blackRooks & (1ULL << to)) capturedKind = PieceKind::Rook;
                else if (position.blackQueens & (1ULL << to)) capturedKind = PieceKind::Queen;
            } else {
                if ((position.whitePawns & (1ULL << to)) | (position.whiteEnPassant & (1ULL << to))) capturedKind = PieceKind::Pawn;
                else if (position.whiteKnights & (1ULL << to)) capturedKind = PieceKind::Knight;
                else if (position.whiteBishops & (1ULL << to)) capturedKind = PieceKind::Bishop;
                else if (position.whiteRooks & (1ULL << to)) capturedKind = PieceKind::Rook;
                else if (position.whiteQueens & (1ULL << to)) capturedKind = PieceKind::Queen;
            }
            if (position.blackEnPassant & (1ULL << to)) removeOwnPiece(to - 8, !white, capturedKind);
            else if (position.whiteEnPassant & (1ULL << to)) removeOwnPiece(to + 8, !white, capturedKind);
            else removeOwnPiece(to, !white, capturedKind);
        }

        removeOwnPiece(from, white, kind);
        addOwnPiece(to, white, kind);

        int ownKing = white ? lsb(position.whiteKing)
                            : lsb(position.blackKing);
        bool legal = white ? !isSquareAttacked(ownKing, false)
                           : !isSquareAttacked(ownKing, true);

        bool givesCheck = false;
        if (legal) {
            int enemyKing = white ? lsb(position.blackKing)
                                  : lsb(position.whiteKing);
            givesCheck = white ? isSquareAttacked(enemyKing, true)
                               : isSquareAttacked(enemyKing, false);
        }

        removeOwnPiece(to, white, kind);
        addOwnPiece(from, white, kind);
        if (isCapture) {
            if (position.blackEnPassant & (1ULL << to)) addOwnPiece(to - 8, !white, capturedKind);
            else if (position.whiteEnPassant & (1ULL << to)) addOwnPiece(to + 8, !white, capturedKind);
            else addOwnPiece(to, !white, capturedKind);
        }

        if (legal) {
            Move mv{from, to, kind};
            if (isCapture)
                position.moveOrder.push_front(mv);
            else
                position.moveOrder.push_back(mv);
        }
    };
    Bitboard pawns = white ? position.whitePawns : position.blackPawns;
    while (pawns) {
        int from = lsb(pawns);
        Bitboard targets = white ? WhitePawnMovement(from, position.blackPieces, position.whitePieces, position)
                                 : BlackPawnMovement(from, position.blackPieces, position.whitePieces, position);
        while (targets) {
            int to = lsb(targets);
            tryMove(from, to, PieceKind::Pawn);
            targets &= targets - 1;
        }
        pawns &= pawns - 1;
    }
    Bitboard knights = white ? position.whiteKnights : position.blackKnights;
    while (knights) {
        int from = lsb(knights);
        Bitboard targets = white ? KnightMovement(from, position.whitePieces, true)
                                 : KnightMovement(from, position.blackPieces, true);
        while (targets) {
            int to = lsb(targets);
            tryMove(from, to, PieceKind::Knight);
            targets &= targets - 1;
        }
        knights &= knights - 1;
    }
    Bitboard bishops = white ? position.whiteBishops : position.blackBishops;
    while (bishops) {
        int from = lsb(bishops);
        Bitboard targets = white ? BishopMovement(from, position.whitePieces, position.blackPieces, true)
                                 : BishopMovement(from, position.blackPieces, position.whitePieces, true);
        while (targets) {
            int to = lsb(targets);
            tryMove(from, to, PieceKind::Bishop);
            targets &= targets - 1;
        }
        bishops &= bishops - 1;
    }
    Bitboard rooks = white ? position.whiteRooks : position.blackRooks;
    while (rooks) {
        int from = lsb(rooks);
        Bitboard targets = white ? RookMovement(from, position.whitePieces, position.blackPieces, true)
                                 : RookMovement(from, position.blackPieces, position.whitePieces, true);
        while (targets) {
            int to = lsb(targets);
            tryMove(from, to, PieceKind::Rook);
            targets &= targets - 1;
        }
        rooks &= rooks - 1;
    }
    Bitboard queens = white ? position.whiteQueens : position.blackQueens;
    while (queens) {
        int from = lsb(queens);
        Bitboard targets = white ? QueenMovement(from, position.whitePieces, position.blackPieces, true)
                                 : QueenMovement(from, position.blackPieces, position.whitePieces, true);
        while (targets) {
            int to = lsb(targets);
            tryMove(from, to, PieceKind::Queen);
            targets &= targets - 1;
        }
        queens &= queens - 1;
    }
    Bitboard king = white ? position.whiteKing : position.blackKing;
    int from = lsb(king);
    Bitboard kingTargets = white ? KingMovement(from, position.whitePieces, true, position)
                                 : KingMovement(from, position.blackPieces, false, position);
    while (kingTargets) {
        int to = lsb(kingTargets);
        tryMove(from, to, PieceKind::King);
        kingTargets &= kingTargets - 1;
    }
}


vector<vector<Move>> ThreadContainers(Position position, int threads) {
    int containerNumber = 0;
    vector<Move> threadContainer = {};
    vector<vector<Move>> result = {};
    for(int i = 0; i < threads; i++){
        result.emplace_back(threadContainer);
    }
    int i = 0;
    for(Move move : position.moveOrder){
        result[i % threads].push_back(move);
        i++;
    }
    return result;
}


float AlphaBeta(Position& position, int depth, float alpha, float beta, bool white, vector<std::uint64_t>& hashBranchHistory) {
    if((position.movesForDraw >= 4) &&
        ((count(hashPositionHistory.begin(), hashPositionHistory.end(), ZobristKey(position)) +
            count(hashBranchHistory.begin(), hashBranchHistory.end(), ZobristKey(position))) >= 2)) return 0;
    if (depth == 0) return GetEval(position);
    GenerateLegalMoves(position);
    if (position.moveOrder.empty()) return GetEval(position);
    if(position.movesForDraw >= 100) return 0;
    if (white) {
        float maxEval = -INF;
        for (Move move : position.moveOrder) {
            Position child = position;
            auto from = BitToCords(move.fromBit);
            auto to = BitToCords(move.toBit);
            if (!MoveRule(from.first, from.second, to.first, to.second, child)) continue;
            hashBranchHistory.push_back(ZobristKey(child));
            float eval = AlphaBeta(child, depth - 1, alpha, beta, false, hashBranchHistory);
            hashBranchHistory.pop_back();
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        float minEval = INF;
        for (Move move : position.moveOrder) {
            Position child = position;
            auto from = BitToCords(move.fromBit);
            auto to = BitToCords(move.toBit);
            if (!MoveRule(from.first, from.second, to.first, to.second, child)) continue;
            hashBranchHistory.push_back(ZobristKey(child));
            float eval = AlphaBeta(child, depth - 1, alpha, beta, true, hashBranchHistory);
            hashBranchHistory.pop_back();
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}
MoveCoords FindBestMove(Position position, int depth, int threads) {
    std::uint16_t move = ReadMoveFromBook(ZobristKey(position));
    if (move != 0) {
        int to = move & 63;
        int from = (move >> 6) & 63;
        if ((1ULL << from) & position.blackKing) {
            switch (move) {
            case 0x0F3F: to = 62; break;
            case 0x0F38: to = 58; break;
            }
        }
        if ((1ULL << from) & position.whiteKing) {
            switch (move) {
            case 0x0107: to = 6; break;
            case 0x0100: to = 2; break;
            }
        }
        auto [x1, y1] = BitToCords(from);
        auto [x2, y2] = BitToCords(to);
        return {x1, y1, x2, y2};
    }
    GenerateLegalMoves(position);
    vector<vector<Move>> threadContainers = ThreadContainers(position, threads);
    vector<MoveCoords> bestMoves(threads);
    vector<float> bestValues(threads);
    bool white = position.isWhitesMove;
    vector<thread> workers;
    vector<char> foundSmth(threads);
    for(int i = 0; i < threads; i++){
        workers.emplace_back([&, i](){
            float alpha = -INF;
            float beta = INF;
            float bestValue = white ? -INF : INF;
            MoveCoords bestMove{};
            bool found = false;
            vector<std::uint64_t> hashBranchHistory;
            for (Move move : threadContainers[i]) {
                Position child = position;
                auto from = BitToCords(move.fromBit);
                auto to = BitToCords(move.toBit);
                if (!MoveRule(from.first, from.second, to.first, to.second, child)) continue;
                hashBranchHistory.push_back(ZobristKey(child));
                float value = AlphaBeta(child, depth - 1, alpha, beta, !white, hashBranchHistory);
                hashBranchHistory.pop_back();
                if (white) {
                    if (value > bestValue) {
                        bestValue = value;
                        bestMove = {from.first, from.second, to.first, to.second};
                        found = true;
                    }
                    alpha = std::max(alpha, value);
                } else {
                    if (value < bestValue) {
                        bestValue = value;
                        bestMove = {from.first, from.second, to.first, to.second};
                        found = true;
                    }
                    beta = std::min(beta, value);
                }
                if (beta <= alpha) break;
            }
            if(found){
                bestMoves[i] = (bestMove);
                bestValues[i] = bestValue;
                foundSmth[i] = true;
            }
            else{
                foundSmth[i] = false;
            }
        });
    }
    for (auto& w : workers) w.join();

    float maxValue = white ? -INF : INF;
    int bestMovenumber = -INF;
    if(white){
        for(int i = 0; i < threads; i++){
            if(foundSmth[i] && bestValues[i] > maxValue){
                maxValue = bestValues[i];
                bestMovenumber = i;
            }
        }
    }
    else{
        for(int i = 0; i < threads; i++){
            if(foundSmth[i] && bestValues[i] < maxValue){
                maxValue = bestValues[i];
                bestMovenumber = i;
            }
        }
    }
    bool foundFlag = false;
    for(bool r : foundSmth){
        if(r == true){
            foundFlag = true;
        }
    }
    if(foundFlag){
        return bestMoves[bestMovenumber];
    }
    else{
        return {-1, -1, -1, -1};
    }

}