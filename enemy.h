#ifndef ENEMY_H
#define ENEMY_H

#include <QGraphicsPixmapItem> // Changed to support Images
#include <QObject>

class Enemy : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    Enemy(int x, int y, int range);
    void updatePosition();

private:
    int startX;
    int patrolRange;
    int direction;
};

#endif // ENEMY_H
