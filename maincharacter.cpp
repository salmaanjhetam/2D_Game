#include "maincharacter.h"
#include <QTimer>
#include <QKeyEvent>
#include <QMessageBox>
#include <QTransform>
#include <QGraphicsScene>
#include "kunai.h"
#include <QDebug>

#include <QRect>
#include <QPoint>
#include <QColor>

#include "zombie.h"

mainCharacter::mainCharacter(QGraphicsView *v)
{
    view = v;
    up = down = left = right = false;

    imgPos = 0;
    action = "Idle";
    setPixmap(QPixmap(":/new/Resources/Character/Resources/Character/" +
                      action + "__00" + QString::number(imgPos) + ".png"));
    setScale(0.5);

    //setTransformOriginPoint(boundingRect().width()-450, boundingRect().height()-450);

    setTransformOriginPoint(x()-150, y()-50);

    timer = new QTimer();
    connect(timer, SIGNAL(timeout()), this, SLOT(FPS()));
    timer->start(50);

    speed = 10;

    waves = 500;

    dead = false;

    feet = new QGraphicsRectItem(50, 438, 150, 20, this);
    feet->setPen(QColor(250, 0, 0));

}

mainCharacter::~mainCharacter()
{
    delete view;
}

void mainCharacter::FPS()
{
    //qDebug() << "hitNinja";

    if(x() > waves)
    {
        waves += 500;
        Zombie *z = new Zombie(this);
        z->setX(x()-500);
        scene()->addItem(z);
    }

    timerEvent(new QTimerEvent(16));

    keyInputs();

    if(action == "Run")
    {
        if(speed < 20)
        {
            if(speed < 10)
                speed = 10;
            speed *= 1.1;
        }

        setX(x()+(speed*transform().m11()));


        if(transform().m11() == -1 && !keys_pressed.contains(Qt::Key_Left))
        {
            action = "Idle";
            speed = 10;
        }
        if(transform().m11() == 1 && !keys_pressed.contains(Qt::Key_Right))
        {
            action = "Idle";
            speed = 10;
        }
    }
    if(action == "Throw")
    {
        if(imgPos == 9)
            action = "Idle";
        if(imgPos == 3)
        {
            Kunai *k = new Kunai(transform().m11()*70);
            k->setPos(this->x()+(transform().m11()*150), this->y()+130);
            k->setRotation(transform().m11()*90);
            this->scene()->addItem(k);
        }

    }
    if(action == "Slide")
    {
        if(speed > 0)
            speed--;
        setX(x()+(speed*transform().m11()));
    }

    imgPos++;
    if(imgPos > 9)
        imgPos = 0;


    setPixmap(QPixmap(":/new/Resources/Character/Resources/Character/" +
                      action + "__00" + QString::number(imgPos) + ".png"));


}

void mainCharacter::deathFPS()
{
    setPixmap(QPixmap(":/new/Resources/Character/Resources/Character/Dead__00" + QString::number(imgPos) + ".png"));
    if(imgPos == 8)
    {
        qDebug() << "hit";
        disconnect(timer, SIGNAL(timeout()), this, SLOT(deathFPS()));
    }
    if(imgPos < 9)
    {
        imgPos++;
    }
}

void mainCharacter::keyPressEvent(QKeyEvent *e)
{
    keys_pressed.insert(e->key());
}
void mainCharacter::keyReleaseEvent(QKeyEvent *e)
{
    keys_pressed.remove(e->key());
}

void mainCharacter::keyInputs()
{
    if(keys_pressed.contains(Qt::Key_Up))
    {
        if(action == "Slide")
        {
            setY(y()-70);
            feet->setY(feet->y()+130);
        }
        if(action != "Jump")
            imgPos = 0;
        action = "Jump";
    }
    else if(action == "Jump")
    {
        if(imgPos == 9)
        {
            action = "Idle";
        }
    }
    if(keys_pressed.contains(Qt::Key_Down))
    {
        imgPos = 0;
        if(action == "Idle")
            action = "Throw";

        if(action == "Run")
        {
            setY(y()+70);
            action = "Slide";
            feet->setY(feet->y()-130);
        }
    }
    else if(action == "Slide")
    {
        if(imgPos > 6)
        {
            setY(y()-70);
            action = "Idle";
            feet->setY(feet->y()+130);
        }
    }
    if(action == "Idle" || action == "Throw")
    {
        if(keys_pressed.contains(Qt::Key_Right))
        {
            QTransform t = transform();
            t.setMatrix(1, 0, 0, 0, 1, 0, 0, 0, 1);
            setTransform(t);
            if(action == "Idle")
            {
                action = "Run";
            }
        }
        if(keys_pressed.contains(Qt::Key_Left))
        {
            QTransform t = transform();
            t.setMatrix(-1, 0, 0, 0, 1, 0, 0, 0, 1);
            setTransform(t);
            if(action == "Idle")
            {
                action = "Run";
            }
        }
    }
}

void mainCharacter::Dead()
{
    dead = true;
    disconnect(timer, SIGNAL(timeout()), this, SLOT(FPS()));
    connect(timer, SIGNAL(timeout()), this, SLOT(deathFPS()));
    imgPos = 0;
}

bool mainCharacter::getDead() const
{
    return dead;
}

void mainCharacter::set_Up(bool x)
{
    up = x;
}
void mainCharacter::set_Down(bool x)
{
    down = x;
}
void mainCharacter::set_Left(bool x)
{
    left = x;
}
void mainCharacter::set_Right(bool x)
{
    right = x;
}

void mainCharacter::timerEvent(QTimerEvent*) {
    // Current center of the view
    QPointF currentCenter = view->mapToScene(view->viewport()->rect().center());

    // Target center = ninja's scene position
    QPointF targetCenter = sceneBoundingRect().center();

    // Smoothly interpolate between the two (lerp)
    qreal speed = 0.1;  // 0 = no movement, 1 = instant snap
    QPointF newCenter = currentCenter + (targetCenter - currentCenter) * speed;

    view->centerOn(newCenter);
}
