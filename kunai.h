#ifndef KUNAI_H
#define KUNAI_H
#include <QGraphicsPixmapItem>
#include <QTimer>
#include "zombie.h"

class Kunai : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    Kunai(int s);

public slots:
    void FPS();
    void deleteThis();

private:
    QTimer *timer;
    int speed, gravity;
    Zombie *zombie;

    void tilt();

};

#endif // KUNAI_H
