#include "screen.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Screen S;

    S.show();

    return a.exec();
}
