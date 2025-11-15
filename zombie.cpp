#include "zombie.h"
#include <QDebug>
#include <QGraphicsScene>

Zombie::Zombie(mainCharacter *ninja)
{
    n = ninja;
    setY(-40);
    setTransformOriginPoint(x()-200, y());
    setPixmap(QPixmap(":/new/Resources/Zombie/Resources/Zombie/Idle (1).png"));

    setScale(0.5);

    timer = new QTimer();

    connect(timer, SIGNAL(timeout()), this, SLOT(FPS()));
    timer->start(60);

    action = "Idle";
    imgPos = 1;

    blood = NULL;
}

Zombie::~Zombie()
{
    delete timer;
    //delete blood;
}

void Zombie::dead()
{
    if(blood == NULL)
    {
        qDebug() << "hit0";
        blood = new QGraphicsPixmapItem(QPixmap(":/new/Resources/Blood/Resources/Blood/Blood_1.png"));
        blood->setPos(x(), y()+150);
        blood->setScale(0.5);
        scene()->addItem(blood);

        qDebug() << "hit0.1";
        disconnect(timer, SIGNAL(timeout()), this, SLOT(FPS()));
        connect(timer, SIGNAL(timeout()), this, SLOT(deathFPS()));
        timer->start(80);
        imgPos = 1;
        qDebug() << "hit0.2";
    }
}

void Zombie::FPS()
{
    if(n->getDead())
    {
        if(action != "Idle")
        {
            imgPos = 1;
            action = "Idle";
        }
        else
        {
            if(imgPos < 15)
                imgPos++;
            else
                imgPos = 1;
        }
    }
    else
    {

        if(n->x() > x())
        {
            QTransform t = transform();
            t.setMatrix(1, 0, 0, 0, 1, 0, 0, 0, 1);
            setTransform(t);
        }
        else
        {
            QTransform t = transform();
            t.setMatrix(-1, 0, 0, 0, 1, 0, 0, 0, 1);
            setTransform(t);
        }

        if(abs(n->x()-x()) <= 200)
        {
            if(imgPos < 4)
                setX(x()+(transform().m11()*8));
            if(imgPos < 8)
                imgPos++;
            else
                imgPos = 1;

            if(transform().m11() > 0)
            {
                if(n->x() > x())
                {
                    if(action != "Attack")
                    {
                        imgPos = 1;
                        action = "Attack";
                    }
                }
            }
            else
            {
                if(n->x() < x())
                {
                    if(action != "Attack")
                    {
                        imgPos = 1;
                        action = "Attack";
                    }
                }
            }

            QList<QGraphicsItem *> colliding_items = collidingItems();
            for (int i = 0, t = colliding_items.size(); i < t; ++i)
            {
                if (colliding_items[i] == n)
                {
                    if(!n->getDead())
                        n->Dead();
                }
            }

        }

        else
        {
            setX(x()+10);
            if(imgPos < 10)
                imgPos++;
            else
                imgPos = 1;

            if(action != "Walk")
            {
                imgPos = 1;
                action = "Walk";
            }
        }
    }


    setPixmap(QPixmap(":/new/Resources/Zombie/Resources/Zombie/"+ action +" ("+ QString::number(imgPos) +").png"));
}

void Zombie::deathFPS()
{
    if(imgPos == 12)
    {
        scene()->removeItem(this);
        delete this;
        return;
    }

    if(imgPos < 12)
        imgPos++;
    else
        imgPos = 1;

    qDebug() << "hit1";
    if(imgPos < 9)
    {
        if(imgPos == 3)
        {
            setY(y()+40);
        }

        blood->setPos(x()+10, y()+150);
        blood->setPixmap(QPixmap(":/new/Resources/Blood/Resources/Blood/Blood_"+ QString::number(imgPos) +".png"));
    }

    qDebug() << "hit2";
    if(imgPos == 11)
    {
        scene()->removeItem(blood);
    }

    setPixmap(QPixmap(":/new/Resources/Zombie/Resources/Zombie/Dead ("+ QString::number(imgPos) +").png"));
    qDebug() << "hit3";
    qDebug() << imgPos;

}
