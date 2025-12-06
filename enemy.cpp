#include "enemy.h"
#include <QPixmap>
#include <QDebug>
#include <QBrush>

Enemy::Enemy(int x, int y, int range)
    : startX(x), patrolRange(range), direction(1)
{
    setPos(x, y);

    // 1. Load the Goomba Image
    // Ensure "goomba.png" is inside your resource file under /images/
    QPixmap enemyImage(":/images/goomba.png");

    if (enemyImage.isNull()) {
        qDebug() << "ERROR: goomba.png failed to load! (Check resource path)";

        // Fallback: Magenta Box so you can see where it IS, even if image fails
        QPixmap error(40, 40);
        error.fill(Qt::magenta);
        setPixmap(error);
    }
    else {
        qDebug() << "SUCCESS: Goomba loaded!";

        // 2. Handle Sprite Sheet (Crop the first frame)
        // We take a square chunk from the left side of the image
        int h = enemyImage.height();
        QPixmap singleFrame = enemyImage.copy(0, 0, h, h);

        // 3. Scale to 40x40 standard size
        setPixmap(singleFrame.scaled(40, 40, Qt::KeepAspectRatio));
    }
}

void Enemy::updatePosition()
{
    // 1. Move
    setX(x() + (direction * 2));

    // 2. Check Boundaries
    if (x() > startX + patrolRange) direction = -1; // Turn Left
    else if (x() < startX) direction = 1;           // Turn Right

    // 3. Face the correct direction
    setTransformOriginPoint(boundingRect().center());
    if (direction == -1) {
        setTransform(QTransform()); // Face Left
    } else {
        QTransform transform;
        transform.scale(-1, 1); // Flip to Face Right
        setTransform(transform);
    }
}
