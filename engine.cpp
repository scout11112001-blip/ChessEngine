#include "engine.h"
#include "bitboard.h"
#include <cstdlib>
#include <algorithm>
#include <thread>
#include "zobrist.h"
#include <cmath>

int MateCondition(Position& position){
    Bitboard attackingPawn = 0;
    Bitboard attackingKnight = 0;
    Bitboard attackingRook = 0;
    Bitboard attackingBishop = 0;
    Bitboard attackingQueen = 0;
    Bitboard kingMainDiagonal = 0;
    Bitboard kingAntiDiagonal = 0;
    Bitboard kingFile = 0;
    Bitboard kingRank = 0;
    bool doubleCheck = false;
    bool attackOnRank = false;
    bool attackOnFile = false;
    bool attackOnMainDiagonal = false;
    bool attackOnAntiDiagonal = false;

    if (!position.blackKingInCheck && !position.whiteKingInCheck) return 0;

    bool isWhite = !position.blackKingInCheck;
    Bitboard sameColourPawns = isWhite ? position.whitePawns : position.blackPawns;
    Bitboard sameColourKnights = isWhite ? position.whiteKnights : position.blackKnights;
    Bitboard sameColourBishops = isWhite ? position.whiteBishops : position.blackBishops;
    Bitboard sameColourRooks = isWhite ? position.whiteRooks : position.blackRooks;
    Bitboard sameColourQueens = isWhite ? position.whiteQueens : position.blackQueens;
    Bitboard sameColourKing = isWhite ? position.whiteKing : position.blackKing;
    Bitboard& sameColourPieces = isWhite ? position.whitePieces : position.blackPieces;
    Bitboard enemyPawns = isWhite ? position.blackPawns : position.whitePawns;
    Bitboard enemyKnights = isWhite ? position.blackKnights : position.whiteKnights;
    Bitboard enemyBishops = isWhite ? position.blackBishops : position.whiteBishops;
    Bitboard enemyRooks = isWhite ? position.blackRooks : position.whiteRooks;
    Bitboard enemyQueens = isWhite ? position.blackQueens : position.whiteQueens;
    Bitboard enemyPieces = isWhite ? position.blackPieces : position.whitePieces;
    Bitboard enemyEnPassant = isWhite ? position.blackEnPassant : position.whiteEnPassant;
    Bitboard allPieces = sameColourPieces | enemyPieces;
    int kingBit = lsb(sameColourKing);
    int moveSgn = isWhite ? 1 : -1;
    int mateResult = isWhite ? -999 : 999;

    for (Bitboard diagonal:MAIN_DIAGONALS){
        if (diagonal & sameColourKing){
            kingMainDiagonal |= diagonal;
        }
    }
    for (Bitboard diagonal:ANTI_DIAGONALS){
        if (diagonal & sameColourKing){
            kingAntiDiagonal |= diagonal;
        }
    }
    for (Bitboard file:FILES){
        if (file & sameColourKing){
            kingFile |= file;
        }
    }
    for (Bitboard rank:RANKS){
        if (rank & sameColourKing){
            kingRank |= rank;
        }
    }

    Bitboard enemyPawnCheck = enemyPawns;
    while(enemyPawnCheck){
        int pawnBit = lsb(enemyPawnCheck);
        if ((abs((pawnBit % 8) - (kingBit % 8)) == 1) &&
            (((pawnBit - kingBit) * moveSgn == 7) ||
            ((pawnBit - kingBit) * moveSgn == 9))){
            attackingPawn |= (1ULL << pawnBit);
            break;
        }
        enemyPawnCheck &= enemyPawnCheck -1;
    }
    Bitboard enemyKnightCheck = enemyKnights;
    while(enemyKnightCheck){
        int knightBit = lsb(enemyKnightCheck);
        if ((abs((knightBit % 8) - (kingBit % 8)) <= 2) &&
            (((knightBit - kingBit) == -17) ||
            ((knightBit - kingBit) == -15) ||
            ((knightBit - kingBit) == -10) ||
            ((knightBit - kingBit) == -6) ||
            ((knightBit - kingBit) == 17) ||
            ((knightBit - kingBit) == 15) ||
            ((knightBit - kingBit) == 10) ||
            ((knightBit - kingBit) == 6))){
            attackingKnight |= (1ULL << knightBit);
            break;
        }
        enemyKnightCheck &= enemyKnightCheck -1;
    }
    Bitboard pieceMask = 0;
    Bitboard enemyRookCheck = enemyRooks;
    Bitboard enemyQueenCheck = enemyQueens;
    while(enemyRookCheck){// FILE
        int rookBit = lsb(enemyRookCheck);
        pieceMask = (1ULL << rookBit);
        if ((pieceMask & kingFile) &&
            (RookMovement(rookBit, enemyPieces, sameColourPieces, true) & sameColourKing)){
            attackingRook = (1ULL << rookBit);
            attackOnFile = true;
            break;
        }
        enemyRookCheck &= enemyRookCheck -1;
    }
    while(enemyQueenCheck){// FILE
        int queenBit = lsb(enemyQueenCheck);
        pieceMask = (1ULL << queenBit);
        if ((pieceMask & kingFile) &&
            (RookMovement(queenBit, enemyPieces, sameColourPieces, true) & sameColourKing)){
            attackingQueen = (1ULL << queenBit);
            attackOnFile = true;
            break;
        }
        enemyQueenCheck &= enemyQueenCheck -1;
    }
    enemyRookCheck = enemyRooks;
    enemyQueenCheck = enemyQueens;
    while(enemyRookCheck){// RANK
        int rookBit = lsb(enemyRookCheck);
        pieceMask = (1ULL << rookBit);
        if ((pieceMask & kingRank) &&
            (RookMovement(rookBit, enemyPieces, sameColourPieces, true) & sameColourKing)){
            attackingRook = (1ULL << rookBit);
            attackOnRank = true;
            break;
        }
        enemyRookCheck &= enemyRookCheck -1;
    }
    while(enemyQueenCheck){// RANK
        int queenBit = lsb(enemyQueenCheck);
        pieceMask = (1ULL << queenBit);
        if ((pieceMask & kingRank) &&
            (RookMovement(queenBit, enemyPieces, sameColourPieces, true) & sameColourKing)){
            attackingQueen = (1ULL << queenBit);
            attackOnRank = true;
            break;
        }
        enemyQueenCheck &= enemyQueenCheck -1;
    }
    Bitboard enemyBishopCheck = enemyBishops;
    enemyQueenCheck = enemyQueens;
    while(enemyBishopCheck){// MAIN_DIAGONAL
        int bishopBit = lsb(enemyBishopCheck);
        pieceMask = (1ULL << bishopBit);
        if ((pieceMask & kingMainDiagonal) &&
            (BishopMovement(bishopBit, enemyPieces, sameColourPieces, true) & sameColourKing)){
            attackingBishop = (1ULL << bishopBit);
            attackOnMainDiagonal = true;
            break;
        }
        enemyBishopCheck &= enemyBishopCheck -1;
    }
    while(enemyQueenCheck){// MAIN_DIAGONAL
        int queenBit = lsb(enemyQueenCheck);
        pieceMask = (1ULL << queenBit);
        if ((pieceMask & kingMainDiagonal) &&
            (BishopMovement(queenBit, enemyPieces, sameColourPieces, true) & sameColourKing)){
            attackingQueen = (1ULL << queenBit);
            attackOnMainDiagonal = true;
            break;
        }
        enemyQueenCheck &= enemyQueenCheck -1;
    }
    enemyBishopCheck = enemyBishops;
    enemyQueenCheck = enemyQueens;
    while(enemyBishopCheck){// ANTI_DIAGONAL
        int bishopBit = lsb(enemyBishopCheck);
        pieceMask = (1ULL << bishopBit);
        if ((pieceMask & kingAntiDiagonal) &&
            (BishopMovement(bishopBit, enemyPieces, sameColourPieces, true) & sameColourKing)){
            attackingBishop = (1ULL << bishopBit);
            attackOnAntiDiagonal = true;
            break;
        }
        enemyBishopCheck &= enemyBishopCheck -1;
    }
    while(enemyQueenCheck){// ANTI_DIAGONAL
        int queenBit = lsb(enemyQueenCheck);
        pieceMask = (1ULL << queenBit);
        if ((pieceMask & kingAntiDiagonal) &&
            (BishopMovement(queenBit, enemyPieces, sameColourPieces, true) & sameColourKing)){
            attackingQueen = (1ULL << queenBit);
            attackOnAntiDiagonal = true;
            break;
        }
        enemyQueenCheck &= enemyQueenCheck -1;
    }

    if (((attackingPawn != 0) + (attackingKnight != 0) + (attackingBishop != 0) + (attackingRook != 0) + (attackingQueen != 0)) >= 2){
        doubleCheck = true;
    }

    if (doubleCheck){
        if ((KingMovement(kingBit, isWhite, position)) != 0){
            return 0;
        }
        else{
            return mateResult;
        }
    }
    else{
        if (KingMovement(kingBit, isWhite, position) != 0) return 0;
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
        int attackingPieceBit = lsb(attackingPieceMask);
        pair<int, int> attackingCords = BitToCords(attackingPieceBit);
        pair<int, int> attackingCordsEnPassant = attackingCords;
        Bitboard capturers = 0;
        Bitboard pawnsCapture = sameColourPawns;
        while (pawnsCapture){
            int capturerBit = lsb(pawnsCapture);
            if (PawnAttacks(capturerBit, isWhite) & attackingPieceMask) capturers |= (1ULL << capturerBit);
            if ((attackingPawn != 0) && (PawnAttacks(capturerBit, isWhite) & enemyEnPassant)){
                capturers |= (1ULL << capturerBit);
                int attakingEnPasantBit = lsb(enemyEnPassant);
                attackingCordsEnPassant = BitToCords(attakingEnPasantBit);
            }
            pawnsCapture &= pawnsCapture - 1;
        }
        Bitboard knightsCapture = sameColourKnights;
        while (knightsCapture){
            int capturerBit = lsb(knightsCapture);
            if (KnightMovement(capturerBit, sameColourPieces, true) & attackingPieceMask) capturers |= (1ULL << capturerBit);
            knightsCapture &= knightsCapture - 1;
        }
        Bitboard bishopsCapture = sameColourBishops;
        while (bishopsCapture){
            int capturerBit = lsb(bishopsCapture);
            if (BishopMovement(capturerBit, sameColourPieces, enemyPieces, true) & attackingPieceMask) capturers |= (1ULL << capturerBit);
            bishopsCapture &= bishopsCapture - 1;
        }
        Bitboard rooksCapture = sameColourRooks;
        while (rooksCapture){
            int capturerBit = lsb(rooksCapture);
            if (RookMovement(capturerBit, sameColourPieces, enemyPieces, true) & attackingPieceMask) capturers |= (1ULL << capturerBit);
            rooksCapture &= rooksCapture - 1;
        }
        Bitboard queensCapture = sameColourQueens;
        while (queensCapture){
            int capturerBit = lsb(queensCapture);
            if (QueenMovement(capturerBit, sameColourPieces, enemyPieces, true) & attackingPieceMask) capturers |= (1ULL << capturerBit);
            queensCapture &= queensCapture - 1;
        }
        while (capturers){
            int capturerBit = lsb(capturers);
            pair<int, int> src = BitToCords(capturerBit);
            Bitboard capturerMask = 0;
            capturerMask |= (1ULL << capturerBit);
            DeletePiece(src.first, src.second, sameColourPieces);
            SetPiece(attackingCords.first, attackingCords.second, sameColourPieces);
            bool kingSafe = (sameColourKing & DangerMask(position, !isWhite, attackingPieceBit)) == 0;
            DeletePiece(attackingCords.first, attackingCords.second, sameColourPieces);
            SetPiece(src.first, src.second, sameColourPieces);
            if (kingSafe) return 0;
            if (capturerMask & sameColourPawns){
                DeletePiece(src.first, src.second, sameColourPieces);
                SetPiece(attackingCordsEnPassant.first, attackingCordsEnPassant.second, sameColourPieces);
                kingSafe = (sameColourKing & DangerMask(position, !isWhite, attackingPieceBit)) == 0;
                DeletePiece(attackingCordsEnPassant.first, attackingCordsEnPassant.second, sameColourPieces);
                SetPiece(src.first, src.second, sameColourPieces);
                if (kingSafe) return 0;
            }
            capturers &= capturers - 1;
        }
        if (attackOnFile){
            Bitboard knightsCheck = sameColourKnights;
            Bitboard bishopsCheck = sameColourBishops;
            Bitboard rooksCheck = sameColourRooks;
            Bitboard queensCheck = sameColourQueens;
            while (knightsCheck) {
                int knightCheckBit = lsb(knightsCheck);
                Bitboard knightsCheckMoves = KnightMovement(knightCheckBit, sameColourPieces, true);
                while (knightsCheckMoves) {
                    int knightBit = lsb(knightsCheckMoves);
                    Bitboard knightMask = (1ULL << knightBit);
                    if ((knightMask & kingFile) && ((knightMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(knightBit);
                        pair<int, int> src = BitToCords(knightCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    knightsCheckMoves &= knightsCheckMoves - 1;
                }
                knightsCheck &= knightsCheck - 1;
            }
            while (bishopsCheck) {
                int bishopCheckBit = lsb(bishopsCheck);
                Bitboard bishopsCheckMoves = BishopMovement(bishopCheckBit, sameColourPieces, enemyPieces, true);
                while (bishopsCheckMoves) {
                    int bishopBit = lsb(bishopsCheckMoves);
                    Bitboard bishopMask = (1ULL << bishopBit);
                    if ((bishopMask & kingFile) && ((bishopMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(bishopBit);
                        pair<int, int> src = BitToCords(bishopCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    bishopsCheckMoves &= bishopsCheckMoves - 1;
                }
                bishopsCheck &= bishopsCheck - 1;
            }
            while (rooksCheck) {
                int rookCheckBit = lsb(rooksCheck);
                Bitboard rooksCheckMoves = RookMovement(rookCheckBit, sameColourPieces, enemyPieces, true);
                while (rooksCheckMoves) {
                    int rookBit = lsb(rooksCheckMoves);
                    Bitboard rookMask = (1ULL << rookBit);
                    if ((rookMask & kingFile) && ((rookMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(rookBit);
                        pair<int, int> src = BitToCords(rookCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    rooksCheckMoves &= rooksCheckMoves - 1;
                }
                rooksCheck &= rooksCheck - 1;
            }
            while (queensCheck) {
                int queenCheckBit = lsb(queensCheck);
                Bitboard queensCheckMoves = QueenMovement(queenCheckBit, sameColourPieces, enemyPieces, true);
                while (queensCheckMoves) {
                    int queenBit = lsb(queensCheckMoves);
                    Bitboard queenMask = (1ULL << queenBit);
                    if ((queenMask & kingFile) && ((queenMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(queenBit);
                        pair<int, int> src = BitToCords(queenCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    queensCheckMoves &= queensCheckMoves - 1;
                }
                queensCheck &= queensCheck - 1;
            }
        }
        if (attackOnRank){
            Bitboard pawnsCheck = sameColourPawns;
            Bitboard knightsCheck = sameColourKnights;
            Bitboard bishopsCheck = sameColourBishops;
            Bitboard rooksCheck = sameColourRooks;
            Bitboard queensCheck = sameColourQueens;
            Bitboard pawnsCheckMoves = 0;
            while(pawnsCheck){
                int pawnCheckBit = lsb(pawnsCheck);
                pawnsCheckMoves = PawnMovement(pawnCheckBit, isWhite, position);
                while(pawnsCheckMoves){
                    int pawnBit = lsb(pawnsCheckMoves);
                    Bitboard pawnMask = (1ULL << pawnBit);
                    if ((pawnMask & kingRank) && ((pawnMask & allPieces) == 0)){
                        pair<int, int> cords = BitToCords(pawnBit);
                        pair<int, int> src = BitToCords(pawnCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    pawnsCheckMoves &= pawnsCheckMoves - 1;
                }
                pawnsCheck &= pawnsCheck - 1;
            }
            while (knightsCheck) {
                int knightCheckBit = lsb(knightsCheck);
                Bitboard knightsCheckMoves = KnightMovement(knightCheckBit, sameColourPieces, true);
                while (knightsCheckMoves) {
                    int knightBit = lsb(knightsCheckMoves);
                    Bitboard knightMask = (1ULL << knightBit);
                    if ((knightMask & kingRank) && ((knightMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(knightBit);
                        pair<int, int> src = BitToCords(knightCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    knightsCheckMoves &= knightsCheckMoves - 1;
                }
                knightsCheck &= knightsCheck - 1;
            }
            while (bishopsCheck) {
                int bishopCheckBit = lsb(bishopsCheck);
                Bitboard bishopsCheckMoves = BishopMovement(bishopCheckBit, sameColourPieces, enemyPieces, true);
                while (bishopsCheckMoves) {
                    int bishopBit = lsb(bishopsCheckMoves);
                    Bitboard bishopMask = (1ULL << bishopBit);
                    if ((bishopMask & kingRank) && ((bishopMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(bishopBit);
                        pair<int, int> src = BitToCords(bishopCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    bishopsCheckMoves &= bishopsCheckMoves - 1;
                }
                bishopsCheck &= bishopsCheck - 1;
            }
            while (rooksCheck) {
                int rookCheckBit = lsb(rooksCheck);
                Bitboard rooksCheckMoves = RookMovement(rookCheckBit, sameColourPieces, enemyPieces, true);
                while (rooksCheckMoves) {
                    int rookBit = lsb(rooksCheckMoves);
                    Bitboard rookMask = (1ULL << rookBit);
                    if ((rookMask & kingRank) && ((rookMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(rookBit);
                        pair<int, int> src = BitToCords(rookCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    rooksCheckMoves &= rooksCheckMoves - 1;
                }
                rooksCheck &= rooksCheck - 1;
            }
            while (queensCheck) {
                int queenCheckBit = lsb(queensCheck);
                Bitboard queensCheckMoves = QueenMovement(queenCheckBit, sameColourPieces, enemyPieces, true);
                while (queensCheckMoves) {
                    int queenBit = lsb(queensCheckMoves);
                    Bitboard queenMask = (1ULL << queenBit);
                    if ((queenMask & kingRank) && ((queenMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(queenBit);
                        pair<int, int> src = BitToCords(queenCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    queensCheckMoves &= queensCheckMoves - 1;
                }
                queensCheck &= queensCheck - 1;
            }
        }
        if (attackOnMainDiagonal){
            Bitboard pawnsCheck = sameColourPawns;
            Bitboard knightsCheck = sameColourKnights;
            Bitboard bishopsCheck = sameColourBishops;
            Bitboard rooksCheck = sameColourRooks;
            Bitboard queensCheck = sameColourQueens;
            Bitboard pawnsCheckMoves = 0;
            while(pawnsCheck){
                int pawnCheckBit = lsb(pawnsCheck);
                pawnsCheckMoves = PawnMovement(pawnCheckBit, isWhite, position);
                while(pawnsCheckMoves){
                    int pawnBit = lsb(pawnsCheckMoves);
                    Bitboard pawnMask = (1ULL << pawnBit);
                    if ((pawnMask & kingMainDiagonal) && ((pawnMask & allPieces) == 0)){
                        pair<int, int> cords = BitToCords(pawnBit);
                        pair<int, int> src = BitToCords(pawnCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    pawnsCheckMoves &= pawnsCheckMoves - 1;
                }
                pawnsCheck &= pawnsCheck - 1;
            }
            while (knightsCheck) {
                int knightCheckBit = lsb(knightsCheck);
                Bitboard knightsCheckMoves = KnightMovement(knightCheckBit, sameColourPieces, true);
                while (knightsCheckMoves) {
                    int knightBit = lsb(knightsCheckMoves);
                    Bitboard knightMask = (1ULL << knightBit);
                    if ((knightMask & kingMainDiagonal) && ((knightMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(knightBit);
                        pair<int, int> src = BitToCords(knightCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    knightsCheckMoves &= knightsCheckMoves - 1;
                }
                knightsCheck &= knightsCheck - 1;
            }
            while (bishopsCheck) {
                int bishopCheckBit = lsb(bishopsCheck);
                Bitboard bishopsCheckMoves = BishopMovement(bishopCheckBit, sameColourPieces, enemyPieces, true);
                while (bishopsCheckMoves) {
                    int bishopBit = lsb(bishopsCheckMoves);
                    Bitboard bishopMask = (1ULL << bishopBit);
                    if ((bishopMask & kingMainDiagonal) && ((bishopMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(bishopBit);
                        pair<int, int> src = BitToCords(bishopCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    bishopsCheckMoves &= bishopsCheckMoves - 1;
                }
                bishopsCheck &= bishopsCheck - 1;
            }
            while (rooksCheck) {
                int rookCheckBit = lsb(rooksCheck);
                Bitboard rooksCheckMoves = RookMovement(rookCheckBit, sameColourPieces, enemyPieces, true);
                while (rooksCheckMoves) {
                    int rookBit = lsb(rooksCheckMoves);
                    Bitboard rookMask = (1ULL << rookBit);
                    if ((rookMask & kingMainDiagonal) && ((rookMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(rookBit);
                        pair<int, int> src = BitToCords(rookCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    rooksCheckMoves &= rooksCheckMoves - 1;
                }
                rooksCheck &= rooksCheck - 1;
            }
            while (queensCheck) {
                int queenCheckBit = lsb(queensCheck);
                Bitboard queensCheckMoves = QueenMovement(queenCheckBit, sameColourPieces, enemyPieces, true);
                while (queensCheckMoves) {
                    int queenBit = lsb(queensCheckMoves);
                    Bitboard queenMask = (1ULL << queenBit);
                    if ((queenMask & kingMainDiagonal) && ((queenMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(queenBit);
                        pair<int, int> src = BitToCords(queenCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    queensCheckMoves &= queensCheckMoves - 1;
                }
                queensCheck &= queensCheck - 1;
            }
        }
        if (attackOnAntiDiagonal){
            Bitboard pawnsCheck = sameColourPawns;
            Bitboard knightsCheck = sameColourKnights;
            Bitboard bishopsCheck = sameColourBishops;
            Bitboard rooksCheck = sameColourRooks;
            Bitboard queensCheck = sameColourQueens;
            Bitboard pawnsCheckMoves = 0;
            while(pawnsCheck){
                int pawnCheckBit = lsb(pawnsCheck);
                pawnsCheckMoves = PawnMovement(pawnCheckBit, isWhite, position);
                while(pawnsCheckMoves){
                    int pawnBit = lsb(pawnsCheckMoves);
                    Bitboard pawnMask = (1ULL << pawnBit);
                    if ((pawnMask & kingAntiDiagonal) && ((pawnMask & allPieces) == 0)){
                        pair<int, int> cords = BitToCords(pawnBit);
                        pair<int, int> src = BitToCords(pawnCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    pawnsCheckMoves &= pawnsCheckMoves - 1;
                }
                pawnsCheck &= pawnsCheck - 1;
            }
            while (knightsCheck) {
                int knightCheckBit = lsb(knightsCheck);
                Bitboard knightsCheckMoves = KnightMovement(knightCheckBit, sameColourPieces, true);
                while (knightsCheckMoves) {
                    int knightBit = lsb(knightsCheckMoves);
                    Bitboard knightMask = (1ULL << knightBit);
                    if ((knightMask & kingAntiDiagonal) && ((knightMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(knightBit);
                        pair<int, int> src = BitToCords(knightCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    knightsCheckMoves &= knightsCheckMoves - 1;
                }
                knightsCheck &= knightsCheck - 1;
            }
            while (bishopsCheck) {
                int bishopCheckBit = lsb(bishopsCheck);
                Bitboard bishopsCheckMoves = BishopMovement(bishopCheckBit, sameColourPieces, enemyPieces, true);
                while (bishopsCheckMoves) {
                    int bishopBit = lsb(bishopsCheckMoves);
                    Bitboard bishopMask = (1ULL << bishopBit);
                    if ((bishopMask & kingAntiDiagonal) && ((bishopMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(bishopBit);
                        pair<int, int> src = BitToCords(bishopCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    bishopsCheckMoves &= bishopsCheckMoves - 1;
                }
                bishopsCheck &= bishopsCheck - 1;
            }
            while (rooksCheck) {
                int rookCheckBit = lsb(rooksCheck);
                Bitboard rooksCheckMoves = RookMovement(rookCheckBit, sameColourPieces, enemyPieces, true);
                while (rooksCheckMoves) {
                    int rookBit = lsb(rooksCheckMoves);
                    Bitboard rookMask = (1ULL << rookBit);
                    if ((rookMask & kingAntiDiagonal) && ((rookMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(rookBit);
                        pair<int, int> src = BitToCords(rookCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    rooksCheckMoves &= rooksCheckMoves - 1;
                }
                rooksCheck &= rooksCheck - 1;
            }
            while (queensCheck) {
                int queenCheckBit = lsb(queensCheck);
                Bitboard queensCheckMoves = QueenMovement(queenCheckBit, sameColourPieces, enemyPieces, true);
                while (queensCheckMoves) {
                    int queenBit = lsb(queensCheckMoves);
                    Bitboard queenMask = (1ULL << queenBit);
                    if ((queenMask & kingAntiDiagonal) && ((queenMask & allPieces) == 0)) {
                        pair<int, int> cords = BitToCords(queenBit);
                        pair<int, int> src = BitToCords(queenCheckBit);
                        DeletePiece(src.first, src.second, sameColourPieces);
                        SetPiece(cords.first, cords.second, sameColourPieces);
                        if (sameColourKing & DangerMask(position, !isWhite)) {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                        } else {
                            DeletePiece(cords.first, cords.second, sameColourPieces);
                            SetPiece(src.first, src.second, sameColourPieces);
                            return 0;
                        }
                    }
                    queensCheckMoves &= queensCheckMoves - 1;
                }
                queensCheck &= queensCheck - 1;
            }
        }
    }
    return mateResult;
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
        if(pieceBit > 47){
            result -= 1;
        }
        else{
            if(pieceBit > 39){
                result -= 1.2;
            }
            else{
                if(pieceBit > 23){
                    result -= 1.5;
                }
                else{
                    if(pieceBit > 15){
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
        Bitboard danger = DangerMask(position, byWhite);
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
        bool isCapture = white ? ((position.blackPieces & (1ULL << to)) | (position.blackEnPassant & (1ULL << to) && (kind == PieceKind::Pawn))) != 0
                               : ((position.whitePieces & (1ULL << to)) | (position.whiteEnPassant & (1ULL << to) && (kind == PieceKind::Pawn))) != 0;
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
            if (position.blackEnPassant & (1ULL << to) && (kind == PieceKind::Pawn)) removeOwnPiece(to - 8, !white, capturedKind);
            else if (position.whiteEnPassant & (1ULL << to) && (kind == PieceKind::Pawn)) removeOwnPiece(to + 8, !white, capturedKind);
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
            if (position.blackEnPassant & (1ULL << to) && (kind == PieceKind::Pawn)) addOwnPiece(to - 8, !white, capturedKind);
            else if (position.whiteEnPassant & (1ULL << to) && (kind == PieceKind::Pawn)) addOwnPiece(to + 8, !white, capturedKind);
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
        Bitboard targets = PawnMovement(from, white, position);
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
    Bitboard kingTargets = KingMovement(from, white, position);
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
    if (position.moveOrder.empty()){
        return (abs(GetEval(position)) != 999) ? 0 : GetEval(position);
    }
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