# ChessEngine

A chess engine written from scratch in C++17 with a small Qt 6 GUI. It started as a learning project: bitboards, alpha-beta search, Zobrist hashing and an opening book, all hand-written.

You play White against the engine, which plays Black.

## Features

- Bitboard position representation and legal move generation (castling, en passant, promotion to a queen). Checked against standard perft positions.
- Alpha-beta search, split across several worker threads at the root. The search runs in the background, so the window stays responsive.
- Polyglot-compatible Zobrist hashing (the standard 781-key table).
- Draw detection inside the search: threefold repetition (counting both the played game and the line being searched) and the 50-move rule.
- Optional opening book in Polyglot `.bin` format. Without a book the engine simply searches.

## Requirements

- A C++17 compiler: **GCC or Clang** (on Windows use the MinGW kit that ships with Qt). MSVC is not supported yet, because the code uses a few GCC/Clang builtins (`__builtin_ctzll`, `__builtin_bswap*`).
- Qt 6 with the Widgets and Concurrent modules (developed with Qt 6.11.1).
- CMake 3.16 or newer.

## Build

```
git clone https://github.com/scout11112001-blip/ChessEngine.git
cd ChessEngine
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=<path to your Qt, e.g. C:/Qt/6.11.1/mingw_64>
cmake --build build
```

Then run `build/ChessEngine` (`build\ChessEngine.exe` on Windows). On Windows the Qt DLLs must be on `PATH`; the easiest way is to open `CMakeLists.txt` in Qt Creator, pick a MinGW kit and press Run.

## Optional files

Neither file is stored in the repository. The project builds and runs without them.

**Piece images.** Put 12 PNG files into a `pieces/` folder next to `CMakeLists.txt`, named `WhitePawn.png`, `WhiteKnight.png`, `WhiteBishop.png`, `WhiteRook.png`, `WhiteQueen.png`, `WhiteKing.png` and the same with the `Black` prefix. Re-run CMake afterwards; the images are embedded into the executable. Without them the board is drawn with Unicode chess symbols.

**Opening book.** Any Polyglot book saved as `book.bin`. The program looks for it in this order:

1. `book.bin` in the project folder (the path is fixed at CMake configure time, handy during development);
2. `book.bin` next to the executable.

If no book is found the engine just searches from the first move.

## Playing

Click one of your pieces, then the target square. Search depth and thread count are set in `ChessBoardWidget::makeEngineMove()` in `chessboardwidget.cpp` (currently depth 8 and 5 threads). Pawns always promote to a queen.

## Project layout

| File | Purpose |
|---|---|
| `bitboard.*` | Position, move rules (`MoveRule`), attack masks |
| `engine.*` | Legal move generation, evaluation, alpha-beta search (`FindBestMove`) |
| `zobrist.*` | Polyglot Zobrist keys and the opening book reader |
| `board.*`, `chessboardwidget.*`, `mainwindow.*`, `main.cpp` | Qt GUI |
| `benchmark.cpp` | Search speed measurement, not part of the CMake build |

`benchmark.cpp` can be built on its own: `g++ -O2 -std=c++17 -I. benchmark.cpp bitboard.cpp engine.cpp zobrist.cpp -o benchmark` (add `-pthread` on Linux). It searches from the starting position, so run it from a folder that has no `book.bin`, otherwise the book answers instantly.

## Status and limitations

- No game-over screen yet (mate, stalemate and draws are handled inside the search, but the GUI does not announce them).
- Human versus engine only. Online play is planned.
- Evaluation is a hand-written heuristic and is not tuned.

## License

MIT, see [LICENSE](LICENSE). Piece images and opening books are not part of this repository and have their own licenses.
