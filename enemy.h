#ifndef ENEMY_H
#define ENEMY_H

#include <QGraphicsRectItem>
#include <QObject>

class Enemy : public QObject, public QGraphicsRectItem
{
    Q_OBJECT
public:
    Enemy(int x, int y, int range);
    void updatePosition(); // Called by the game timer

private:
    int startX;
    int patrolRange;
    int direction; // 1 for right, -1 for left
};

#endif // ENEMY_H
