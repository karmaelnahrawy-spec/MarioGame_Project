#include "enemy.h"
#include <QBrush>

Enemy::Enemy(int x, int y, int range)
    : startX(x), patrolRange(range), direction(1)
{
    setRect(0, 0, 40, 40); // Standard enemy size
    setPos(x, y);
    setBrush(QBrush(Qt::magenta)); // distinct color
}

void Enemy::updatePosition()
{
    // Simple patrol logic
    setX(x() + (direction * 2)); // Move speed 2

    // Check boundaries relative to start position
    if (x() > startX + patrolRange) direction = -1;
    else if (x() < startX) direction = 1;
}
