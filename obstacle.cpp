#include "obstacle.h"

Obstacle::Obstacle(int x, int y, int width, int height, int damage)
    : damageValue(damage)
{
    setRect(0, 0, width, height);
    setPos(x, y);
    // Visual: Red indicates danger
    setBrush(QBrush(Qt::darkRed));
}

int Obstacle::getDamage() const
{
    return damageValue;
}
