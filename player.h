#ifndef PLAYER_H
#define PLAYER_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QPixmap>

class Player : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

public:
    Player(QObject *parent = nullptr);

    void moveLeft();
    void moveRight();
    void jump();
    void applyGravity(); // Handles physics + collisions

    // New features for Milestone 1
    int getLives() const;
    void decreaseLife();
    void resetPosition(); // If they fall off or die
    QPainterPath shape() const override;

private:
    double yVelocity;
    bool isJumping;
    int lives;

    // Helper to prevent getting hit 60 times a second
    bool isInvincible;
    int invincibilityTimer;
};

#endif // PLAYER_H
