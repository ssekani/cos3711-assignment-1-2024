//Application file main.cpp
#include "musicdata.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MusicData w;
    w.show();
    return a.exec();
}
