//Application file main.cpp
#include "information.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Information w;
    w.show();
    return a.exec();
}
