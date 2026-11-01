cmake_minimum_required(VERSION 3.16)

project(ChessEngine VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Concurrent)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

qt_add_executable(ChessEngine
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
    board.h board.cpp
    chessboardwidget.h chessboardwidget.cpp
    bitboard.h bitboard.cpp
    engine.h engine.cpp
    zobrist.h
    zobrist.cpp
)

target_link_libraries(ChessEngine PRIVATE Qt6::Widgets Qt6::Concurrent)

# Piece images are optional (pieces/ is not stored in the repository).
# Embed them only if all 12 files exist; otherwise the build still succeeds.
set(PIECE_NAMES BlackBishop BlackKing BlackKnight BlackPawn BlackQueen BlackRook
                WhiteBishop WhiteKing WhiteKnight WhitePawn WhiteQueen WhiteRook)
set(ALL_PIECES_PRESENT TRUE)
foreach(piece IN LISTS PIECE_NAMES)
    if(NOT EXISTS "${CMAKE_SOURCE_DIR}/pieces/${piece}.png")
        set(ALL_PIECES_PRESENT FALSE)
    endif()
endforeach()
if(ALL_PIECES_PRESENT)
    target_sources(ChessEngine PRIVATE ChessPieces.qrc)
else()
    message(STATUS "pieces/*.png not found - building without piece images")
endif()

# Dev convenience: the program looks for book.bin in the project folder first
# (used only if the file exists there), then next to the executable.
target_compile_definitions(ChessEngine PRIVATE BOOK_DEV_PATH="${CMAKE_SOURCE_DIR}/book.bin")

set_target_properties(ChessEngine PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS ChessEngine
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(ChessEngine)
