#ifndef SCREEN_H
#define SCREEN_H
#include <QMessageBox>
#include <QGraphicsView>
#include <QGraphicsScene>

#include "maincharacter.h"

class Screen : public QGraphicsView
{
public:
    Screen();
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

private:
    QGraphicsScene *scene;
    mainCharacter *ninja;
};

#endif // SCREEN_H
