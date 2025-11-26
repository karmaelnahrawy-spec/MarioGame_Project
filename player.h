#ifndef PLAYER_H
#define PLAYER_H

#include <QGraphicsPixmapItem>
#include <QObject>

class Player : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    Player(QObject *parent = nullptr);

    void moveLeft();
    void moveRight();
    void jump();
    void applyGravity();

private:
    double yVelocity;
    bool isJumping;
};

#endif // PLAYER_H
