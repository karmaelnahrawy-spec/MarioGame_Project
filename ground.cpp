#include "ground.h"
#include <QBrush>

Ground::Ground(int x, int y, int width, int height)
{
    // Draw a rectangle starting from (0,0)
    setRect(0, 0, width, height);

    // THEN move the whole item to the correct location
    setPos(x, y);

    // Give it a color so we can see it
    setBrush(QBrush(Qt::green));
}
