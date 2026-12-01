#include "zobrist.h"
#include <cstdlib>
#include "bitboard.h"
#include <fstream>
#include <filesystem>
#include <cstring>

std::uint64_t ZobristKey(const Position& position){
    std::uint64_t key = 0;
    Bitboard pieceTypes[] = {
    position.blackPawns,
    position.whitePawns,
    position.blackKnights,
    position.whiteKnights,
    position.blackBishops,
    position.whiteBishops,
    position.blackRooks,
    position.whiteRooks,
    position.blackQueens,
    position.whiteQueens,
    position.blackKing,
    position.whiteKing
    };

    for(int pieceTypeNum = 0; pieceTypeNum < 12; pieceTypeNum++){
        while(pieceTypes[pieceTypeNum]){
            int pieceBit = lsb(pieceTypes[pieceTypeNum]);
            key ^= Random64[64 * pieceTypeNum + pieceBit];
            pieceTypes[pieceTypeNum] &= pieceTypes[pieceTypeNum] -1;
        }
    }

    if(position.whiteCastlingRightRight){
        key ^= Random64[768];
    }
    if(position.whiteCastlingRightLeft){
        key ^= Random64[769];
    }
    if(position.blackCastlingRightRight){
        key ^= Random64[770];
    }
    if(position.blackCastlingRightLeft){
        key ^= Random64[771];
    }

    if(position.blackEnPassant){
        int enPassantBit = lsb(position.blackEnPassant);
        if (((position.whitePawns) & ( 1ULL << (enPassantBit - 7))) && (abs((enPassantBit - 7) % 8 - enPassantBit % 8) == 1) ||
            ((position.whitePawns) & ( 1ULL << (enPassantBit - 9))) && (abs((enPassantBit - 9) % 8 - enPassantBit % 8) == 1)){
            key ^= Random64[772 + (enPassantBit % 8)];
        }
    }
    else{
        if(position.whiteEnPassant){
            int enPassantBit = lsb(position.whiteEnPassant);
            if (((position.blackPawns) & ( 1ULL << (enPassantBit + 7))) && (abs((enPassantBit + 7) % 8 - enPassantBit % 8) == 1) ||
                ((position.blackPawns) & ( 1ULL << (enPassantBit + 9))) && (abs((enPassantBit + 9) % 8 - enPassantBit % 8) == 1)){
                key ^= Random64[772 + (enPassantBit % 8)];
            }
        }
    }

    if(position.isWhitesMove){
        key ^= Random64[780];
    }

    return key;
}

std::uint16_t ReadMoveFromBook(const Bitboard positionKey){
    ifstream book(bookPath, ios_base::in | ios_base::binary);
    if(book.is_open()){
        int size = std::filesystem::file_size(bookPath);
        int l = 0, r = size / 16 - 1;
        while(l <= r){
            int m = l + (r - l) / 2;
            char buf[16];
            book.seekg(m*16);
            book.read(buf, 16);
            std::uint64_t key;
            memcpy(&key, buf + 0, 8);
            if(__builtin_bswap64(key) == positionKey){
                std::uint16_t move;
                memcpy(&move,   buf + 8, 2);
                return __builtin_bswap16(move);
            }
            if(__builtin_bswap64(key) < positionKey){
                l = m + 1;
            }
            else{
                r = m - 1;
            }
        }
        return 0;
    }
    else{
        return 0;
    }
}
