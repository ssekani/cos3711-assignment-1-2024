//Application file main.cpp
#include "reviewdata.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ReviewData w;
    w.show();
    return a.exec();
}
