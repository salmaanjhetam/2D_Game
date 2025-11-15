#ifndef ZOMBIE_H
#define ZOMBIE_H

#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QGraphicsRectItem>
#include "maincharacter.h"

class Zombie : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    Zombie(mainCharacter *ninja);
    ~Zombie();
    void dead();

public slots:
    void FPS();
    void deathFPS();

private:
    QTimer *timer;
    int imgPos;
    QString action;
    QGraphicsPixmapItem *blood;
    mainCharacter *n;
};

#endif // ZOMBIE_H
