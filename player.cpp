#include "player.h"
#include <QPixmap>
#include <QBrush>
#include <QList>
#include "ground.h"
#include "obstacle.h"
#include "enemy.h"

Player::Player(QObject *parent)
    : QObject(parent),
    QGraphicsPixmapItem(),
    yVelocity(0),
    isJumping(false),
    lives(3), // Standard 3 lives
    isInvincible(false),
    invincibilityTimer(0)
{
    QPixmap temp(40, 50);
    temp.fill(Qt::blue); // Mario is Blue for now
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
        yVelocity = -15; // Increased jump power slightly
    }
}

int Player::getLives() const { return lives; }

void Player::resetPosition() {
    setPos(100, 510);
    yVelocity = 0;
}

void Player::decreaseLife() {
    if(lives > 0) lives--;
}

void Player::applyGravity()
{
    // 1. Apply Gravity
    yVelocity += 0.8;
    setY(y() + yVelocity);

    // 2. Handle Invincibility Frames
    if(isInvincible) {
        invincibilityTimer--;
        if(invincibilityTimer <= 0) {
            isInvincible = false;
            setOpacity(1.0);
        }
    }

    // 3. Check Collisions
    QList<QGraphicsItem*> collisions = collidingItems();

    for (QGraphicsItem* item : collisions)
    {
        // GROUND COLLISION
        Ground* g = dynamic_cast<Ground*>(item);
        if (g && yVelocity > 0) // Only stand if falling down
        {
            // Simple top collision check
            if (y() < g->y() && (y() + boundingRect().height() - 5) < g->y() + g->boundingRect().height()) {
                setY(g->y() - boundingRect().height());
                yVelocity = 0;
                isJumping = false;
            }
        }

        // ENEMY/OBSTACLE COLLISION (Damage)
        if (!isInvincible) {
            Obstacle* ob = dynamic_cast<Obstacle*>(item);
            Enemy* en = dynamic_cast<Enemy*>(item);

            if (ob || en) {
                decreaseLife(); // Reduce life bar [cite: 12]

                // Visual feedback (flash/transparency)
                isInvincible = true;
                invincibilityTimer = 60; // 1 second roughly
                setOpacity(0.5);

                // Slight bounce back
                yVelocity = -10;
            }
        }
    }

    // 4. Check Fall death (Map boundaries)
    if (y() > 700) {
        decreaseLife();
        resetPosition(); // Restart level/position [cite: 13]
    }
}
