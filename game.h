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

    QList<Enemy*> enemies;
    QGraphicsTextItem *scoreText;
    QGraphicsTextItem *livesText;
    QGraphicsTextItem *messageText;

    int score;
    bool gameStarted;
    bool gameOver;

    void updateGame();
    void updateHUD();
    void resetLevel();

    // --- THIS WAS MISSING! ---
    // This allows the .cpp file to use this function
    void displayMessage(QString text);
};

#endif // GAME_H
