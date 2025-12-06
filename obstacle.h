#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <QGraphicsPixmapItem> // Changed from RectItem to PixmapItem
#include <QObject>

class Obstacle : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    // We keep the same constructor so game.cpp doesn't break
    Obstacle(int x, int y, int width, int height, int damage = 1);

    int getDamage() const;

private:
    int damageValue;
};

#endif // OBSTACLE_H
