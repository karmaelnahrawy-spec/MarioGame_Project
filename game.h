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
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    QGraphicsScene *scene;
    Player *player;
    QTimer *timer;

    QList<Enemy*> enemies;
    QGraphicsTextItem *scoreText;
    QGraphicsTextItem *livesText;
    QGraphicsTextItem *levelText;
    QGraphicsTextItem *messageText;

    int score;
    bool gameStarted;
    bool gameOver;

    int currentLevel;
    static const int maxLevel = 5;

    // --- CORRECT INPUT FLAGS ---
    bool leftPressed = false;
    bool rightPressed = false;
    bool jumpPressed = false;

    void updateGame();
    void updateHUD();
    void resetLevel();
    void displayMessage(QString text);
};

#endif // GAME_H
