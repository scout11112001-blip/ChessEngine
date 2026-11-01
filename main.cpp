#include "mainwindow.h"
#include "zobrist.h"
#include <QApplication>
#include <QCoreApplication>
#include <filesystem>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    bookPath = std::filesystem::path(QCoreApplication::applicationDirPath().toStdWString()) / "book.bin";
    #ifdef BOOK_DEV_PATH
    if (std::filesystem::exists(BOOK_DEV_PATH)) bookPath = BOOK_DEV_PATH;
    #endif
    MainWindow w;
    w.show();
    return QApplication::exec();
}
