#include "game.h"
#include "player.h"
#include "ground.h"
#include <QKeyEvent>
#include <QTimer>

Game::Game(QWidget *parent)
    : QGraphicsView(parent)
{
    // Create the scene
    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 1600, 600);   // Level size
    setScene(scene);

    // Set window size
    setFixedSize(800, 600);

    // Create the player
    player = new Player();
    player->setPos(100, 510);   // correct standing position on ground
    scene->addItem(player);

    // Create ground (long platform)
    Ground *ground = new Ground(0, 560, 2000, 40);
    scene->addItem(ground);

    // TIMER (60 FPS)
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=]() {
        player->applyGravity();
    });
    timer->start(16);
}

void Game::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Left)
        player->moveLeft();

    else if (event->key() == Qt::Key_Right)
        player->moveRight();

    else if (event->key() == Qt::Key_Space)
        player->jump();
}
