#include "player.h"
#include <QPixmap>
#include <QBrush>
#include <QList>
#include <QDebug>
#include "ground.h"
#include "obstacle.h"
#include "enemy.h"

Player::Player(QObject *parent)
    : QObject(parent),
    QGraphicsPixmapItem(),
    yVelocity(0),
    isJumping(false),
    lives(3),
    isInvincible(false),
    invincibilityTimer(0)
{
    // Make sure this path matches your resource tree exactly
    QString path = ":/images/mario.png";
    QPixmap skin(path);

    if (skin.isNull()) {
        qDebug() << "ERROR: Image failed to load at path:" << path;
        QPixmap defaultSkin(150, 150);
        defaultSkin.fill(Qt::blue);
        setPixmap(defaultSkin);
    }
    else {
        // Scale Mario to a good size for 720p resolution
        setPixmap(skin.scaled(80, 80, Qt::KeepAspectRatio));
    }
}

// FIX FOR VIBRATION: Simple collision box
QPainterPath Player::shape() const
{
    QPainterPath path;
    path.addRect(boundingRect());
    return path;
}

void Player::moveLeft()
{
    setX(x() - 5);
    setTransformOriginPoint(boundingRect().center());
    QTransform transform;
    transform.scale(-1, 1);
    setTransform(transform);
}

void Player::moveRight()
{
    setX(x() + 5);
    setTransform(QTransform());
}

void Player::jump()
{
    if (!isJumping)
    {
        isJumping = true;
        yVelocity = -18; // Stronger jump for taller screen
    }
}

int Player::getLives() const { return lives; }

void Player::resetPosition() {
    setPos(100, 500);
    yVelocity = 0;
}

void Player::decreaseLife() {
    if(lives > 0) lives--;
}

void Player::applyGravity()
{
    yVelocity += 0.8;
    setY(y() + yVelocity);

    if(isInvincible) {
        invincibilityTimer--;
        if(invincibilityTimer <= 0) {
            isInvincible = false;
            setOpacity(1.0);
        }
    }

    QList<QGraphicsItem*> collisions = collidingItems();

    // --- CRITICAL FIX: Use this loop style to stop the crash ---
    for (int i = 0; i < collisions.size(); ++i)
    {
        QGraphicsItem* item = collisions[i];

        Ground* g = dynamic_cast<Ground*>(item);
        if (g && yVelocity > 0)
        {
            if (y() < g->y() && (y() + boundingRect().height() - 5) < g->y() + g->boundingRect().height()) {
                setY(g->y() - boundingRect().height());
                yVelocity = 0;
                isJumping = false;
            }
        }
        // --- NEW: Prevent Mario from going THROUGH blocks when jumping up ---
        if (g && yVelocity < 0)  // Mario is moving upward
        {
            // Check hitting the underside of the block
            if ((y() < g->y() + g->boundingRect().height()) &&
                (y() + boundingRect().height() > g->y() + g->boundingRect().height() - 10))
            {
                // Push Mario down slightly
                setY(g->y() + g->boundingRect().height() + 2);

                // Cancel upward movement
                yVelocity = 0;
            }
        }

        if (!isInvincible) {
            Obstacle* ob = dynamic_cast<Obstacle*>(item);
            Enemy* en = dynamic_cast<Enemy*>(item);

            if (ob || en) {
                decreaseLife();
                isInvincible = true;
                invincibilityTimer = 60;
                setOpacity(0.5);
                yVelocity = -10;
            }
        }
    }

    if (y() > 800) { // Increased death height for taller screen
        decreaseLife();
        resetPosition();
    }
}
