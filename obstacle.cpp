#include "obstacle.h"
#include <QPixmap>
#include <QDebug>

Obstacle::Obstacle(int x, int y, int width, int height, int damage)
    : damageValue(damage)
{
    setPos(x, y);

    // 1. Load the Pipe Image
    QPixmap pipeImage(":/images/Pipe.png");

    if (pipeImage.isNull()) {
        qDebug() << "ERROR: Pipe.png failed to load!";

        // Fallback: Red Box
        QPixmap error(width, height);
        error.fill(Qt::red);
        setPixmap(error);
    }
    else {
        // 2. Scale the Pipe to the size requested
        // Pipes are usually taller than they are wide.
        setPixmap(pipeImage.scaled(width, height, Qt::IgnoreAspectRatio));
    }
}

int Obstacle::getDamage() const
{
    return damageValue;
}
