// Отдельная утилита замера скорости поиска, не часть Qt-сборки (не добавлена в CMakeLists).
// Сборка:   g++ -O2 -std=c++17 -I. benchmark.cpp bitboard.cpp engine.cpp zobrist.cpp -o benchmark.exe
// Запуск:   ./benchmark.exe [threads]   (по умолчанию threads=3, как в игре)
#include "bitboard.h"
#include "engine.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>

int main(int argc, char** argv) {
    int numThreads = (argc > 1) ? std::atoi(argv[1]) : 3;
    std::printf("threads = %d   hardware_concurrency = %u\n\n", numThreads, std::thread::hardware_concurrency());

    double prevMs = 0.0;
    for (int depth = 1; depth <= 7; depth++) {
        Position pos; // начальная позиция, ход белых
        auto start = std::chrono::steady_clock::now();
        MoveCoords best = FindBestMove(pos, depth, numThreads);
        auto end = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(end - start).count();

        std::printf("depth=%d  time=%10.1f ms", depth, ms);
        if (prevMs > 0.0) {
            std::printf("   x%.2f vs prev depth", ms / prevMs);
        }
        std::printf("   best=(%d,%d)->(%d,%d)\n", best.fromX, best.fromY, best.toX, best.toY);
        std::fflush(stdout);

        prevMs = ms;
        if (ms > 20000.0) {
            std::printf("stopping early: depth %d already exceeded 20s\n", depth);
            break;
        }
    }
    return 0;
}
