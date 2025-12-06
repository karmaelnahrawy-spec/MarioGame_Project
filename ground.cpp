#include "ground.h"
#include <QBrush>
#include <QPixmap>
#include <QDebug>
#include <QPen> // <--- THIS WAS MISSING!

Ground::Ground(int x, int y, int width, int height)
{
    // Define the shape
    setRect(0, 0, width, height);
    setPos(x, y);

    // 1. Load the Brick Texture
    QPixmap brickImage(":/images/brick3.png");

    if (brickImage.isNull()) {
        // Fallback: Green color if image is missing
        setBrush(QBrush(Qt::green));
    }
    else {
        // 2. Set the Texture
        setBrush(QBrush(brickImage));
    }

    // Remove the black outline for a cleaner look
    setPen(Qt::NoPen);
}
