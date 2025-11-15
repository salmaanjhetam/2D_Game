#include "screen.h"
#include <QKeyEvent>
#include <QDebug>
#include <QColor>

Screen::Screen()
{
    scene = new QGraphicsScene();
    ninja = new mainCharacter(this);

    scene->addRect(-9999, 200, 20000, 2, QColor(0, 50, 50));

    scene->addItem(ninja);

    setScene(scene);

    setBackgroundBrush(Qt::color1);

}

void Screen::keyPressEvent(QKeyEvent *e)
{
    ninja->keyPressEvent(e);
}
void Screen::keyReleaseEvent(QKeyEvent *e)
{
    ninja->keyReleaseEvent(e);
}
