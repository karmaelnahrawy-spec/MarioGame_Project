#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <QGraphicsRectItem>
#include <QBrush>

class Obstacle : public QGraphicsRectItem
{
public:
    // damage: how much health to remove on contact
    Obstacle(int x, int y, int width, int height, int damage = 1);
    int getDamage() const;

private:
    int damageValue;
};

#endif // OBSTACLE_H
