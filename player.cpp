#include "player.h"
#include <QPixmap>
#include "ground.h"

#include "player.h"
#include <QBrush>

Player::Player(QObject *parent)
    : QObject(parent),
    QGraphicsPixmapItem(),
    yVelocity(0),
    isJumping(false)
{
    // TEMPORARY colored rectangle so you can see something
    QPixmap temp(40, 50);
    temp.fill(Qt::red);
    setPixmap(temp);
}

void Player::moveLeft()
{
    setX(x() - 5);
}

void Player::moveRight()
{
    setX(x() + 5);
}

void Player::jump()
{
    if (!isJumping)
    {
        isJumping = true;
        yVelocity = -12;  // upward force
    }
}

void Player::applyGravity()
{
    // Apply gravity
    yVelocity += 0.6;
    setY(y() + yVelocity);

    // Check collisions
    QList<QGraphicsItem*> collisions = collidingItems();

    for (QGraphicsItem* item : collisions)
    {
        Ground* g = dynamic_cast<Ground*>(item);
        if (g)
        {
            // Get ground's top surface in scene coordinates
            qreal groundTop = g->y();

            // Correct player position so they stand on top
            setY(groundTop - boundingRect().height());

            // Stop falling
            yVelocity = 0;
            isJumping = false;
        }
    }
}
