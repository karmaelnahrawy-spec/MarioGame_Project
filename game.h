#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QTimer>
#include <QGraphicsTextItem>
#include <QList>
#include "player.h"
#include "enemy.h"

class Game : public QGraphicsView
{
    Q_OBJECT
public:
    explicit Game(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    QGraphicsScene *scene;
    Player *player;
    QTimer *timer;

    // Milestone 1 Additions
    QList<Enemy*> enemies;
    QGraphicsTextItem *scoreText;
    QGraphicsTextItem *livesText;
    QGraphicsTextItem *messageText; // For Start/Game Over [cite: 19]

    int score;
    bool gameStarted;
    bool gameOver;

    void updateGame(); // Main game loop
    void updateHUD();  // Keeps score on screen [cite: 9]
    void checkWinCondition();
    void resetLevel();
};

#endif // GAME_H
