#ifndef MAINCHARACTER_H
#define MAINCHARACTER_H
#include <QGraphicsPixmapItem>
#include <QGraphicsView>
#include <QObject>
#include <QSet>
#include <QGraphicsRectItem>

class mainCharacter : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    mainCharacter(QGraphicsView *view);
    ~mainCharacter();

    void keyPressEvent(QKeyEvent *event);
    void keyReleaseEvent(QKeyEvent *event);

    void timerEvent(QTimerEvent *event);

    void set_Up(bool x);
    void set_Down(bool x);
    void set_Left(bool x);
    void set_Right(bool x);

    void keyInputs();

    void Dead();

    bool getDead()const;

public slots:
    void FPS();
    void deathFPS();

private:
    QString action;
    QTimer *timer;
    int imgPos, speed;
    bool up, down, left, right;
    QSet<int> keys_pressed;

    int waves;

    QGraphicsView *view;

    bool dead;

    QGraphicsRectItem *feet;

};

#endif // MAINCHARACTER_H
