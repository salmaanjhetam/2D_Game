#include "kunai.h"
#include <QDebug>
#include "maincharacter.h"

Kunai::Kunai(int s)
{
    setPixmap(QPixmap(":/new/Resources/Weapons/Resources/Weapons/Kunai.png"));

    setScale(0.5);

    speed = s;
    gravity = 0;
    timer = new QTimer();

    connect(timer, SIGNAL(timeout()), this, SLOT(FPS()));
    timer->start(50);
}

void Kunai::FPS()
{
    qDebug() << "kunai0";
    setX(x()+speed);

    speed *= 0.95;

    if(abs(speed) < 40)
    {
        setY(y()*1.05);

        tilt();
    }

    if(abs(speed) < 10)
    {
        //disconnect(timer, SIGNAL(timeout()), this, SLOT(FPS()));
        //connect(timer, SIGNAL(timeout()), this, SLOT(deleteThis()));
        //timer->start(4000);
        deleteThis();
    }

    QList<QGraphicsItem *> colliding_items = collidingItems();
        for (int i = 0; i < colliding_items.size(); i++)
        {
            if (typeid(*(colliding_items[i])) == typeid(Zombie))
            {
                // remove them both
                scene()->removeItem(this);
                // delete them both
                Zombie *z = dynamic_cast<Zombie*>(colliding_items[i]);
                z->dead();
                qDebug() << "kunai1";
                deleteThis();
                qDebug() << "kunai2";
                return;
                qDebug() << "kunai3";
            }
        }
}

void Kunai::deleteThis()
{
    if (timer) {
            timer->stop();
            timer->deleteLater();
            timer = nullptr;
        }
        this->deleteLater();
}

void Kunai::tilt()
{
    setRotation(rotation()*1.03);
}
