#include "game.h"
#include "ground.h"
#include "obstacle.h"
#include "enemy.h"
#include <QKeyEvent>
#include <QFont>
#include <QBrush>
#include <QImage>
#include <QDebug>
#include <QGraphicsDropShadowEffect>

Game::Game(QWidget *parent)
    : QGraphicsView(parent), score(0), gameStarted(false), gameOver(false)
{
    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 4000, 720);
    setScene(scene);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFixedSize(1280, 720);
    centerOn(0, 0);

    // TITLE SCREEN
    QPixmap menuImage(":/images/menu.png");
    if (menuImage.isNull()) {
        scene->setBackgroundBrush(Qt::black);
    } else {
        QGraphicsPixmapItem* menuItem = new QGraphicsPixmapItem(menuImage);
        menuItem->setPixmap(menuImage.scaled(1280, 720));
        menuItem->setPos(0,0);
        scene->addItem(menuItem);
    }

    messageText = new QGraphicsTextItem("Press SPACE to Start");
    QFont titleFont("arial", 40, QFont::Bold);
    messageText->setFont(titleFont);
    messageText->setDefaultTextColor(Qt::white);

    QGraphicsDropShadowEffect* effect = new QGraphicsDropShadowEffect();
    effect->setBlurRadius(10);
    effect->setColor(Qt::black);
    effect->setOffset(3,3);
    messageText->setGraphicsEffect(effect);

    messageText->setPos(350, 500);
    scene->addItem(messageText);

    scoreText = nullptr;
    livesText = nullptr;

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Game::updateGame);
}

void Game::keyPressEvent(QKeyEvent *event)
{
    if (!gameStarted) {
        if (event->key() == Qt::Key_Space) {
            scene->clear();
            gameStarted = true;
            resetLevel();
            timer->start(16);
        }
        return;
    }

    if (gameOver) {
        if(event->key() == Qt::Key_R) {
            gameOver = false;
            score = 0;
            resetLevel();
            timer->start(16);
        }
        return;
    }

    if (player) {
        if (event->key() == Qt::Key_Left)
            player->moveLeft();
        else if (event->key() == Qt::Key_Right)
            player->moveRight();
        else if (event->key() == Qt::Key_Space)
            player->jump();
    }
}

void Game::updateGame()
{
    if(!gameStarted || gameOver) return;

    if(player) player->applyGravity();

    for(auto *enemy : enemies) {
        enemy->updatePosition();
    }

    if(player) centerOn(player);

    updateHUD();

    // Game Over
    if (player && player->getLives() <= 0) {
        displayMessage("GAME OVER! Press R");
        gameOver = true;
        timer->stop();
    }

    // --- LEVEL COMPLETE LOGIC ---
    if (player && player->x() > 3800) {
        // This is the new text you requested
        displayMessage("Level Finished!\nMoving to Next Level...");
        gameOver = true;
        timer->stop();
    }
}

void Game::displayMessage(QString text) {
    if(messageText && scene->items().contains(messageText)) {
        scene->removeItem(messageText);
        delete messageText;
    }

    messageText = new QGraphicsTextItem(text);
    messageText->setFont(QFont("arial", 40, QFont::Bold));
    messageText->setDefaultTextColor(Qt::green); // Green for Success

    if(player)
        messageText->setPos(player->x() - 300, 300);
    else
        messageText->setPos(300, 300);

    scene->addItem(messageText);
}

void Game::updateHUD()
{
    QPointF viewTopLeft = mapToScene(0, 0);
    if(scoreText) {
        scoreText->setPos(viewTopLeft.x() + 20, viewTopLeft.y() + 20);
        scoreText->setPlainText(QString("Score: ") + QString::number(score));
    }
    if(livesText) {
        livesText->setPos(viewTopLeft.x() + 20, viewTopLeft.y() + 60);
        if(player) livesText->setPlainText(QString("Lives: ") + QString::number(player->getLives()));
    }
}

void Game::resetLevel()
{
    scene->clear();
    enemies.clear();
    messageText = nullptr;

    // Background
    QPixmap sky(":/images/sky.png");
    if (!sky.isNull()) {
        int skyW = sky.width();
        if(skyW > 0) {
            for (int x = 0; x < 4000; x += skyW) {
                QGraphicsPixmapItem* skyTile = new QGraphicsPixmapItem(sky);
                skyTile->setPixmap(sky.scaled(skyW, 720));
                skyTile->setPos(x, 0);
                skyTile->setZValue(-2);
                scene->addItem(skyTile);
            }
        }
    } else {
        scene->setBackgroundBrush(Qt::cyan);
    }

    // Ground Visuals
    QPixmap groundImg(":/images/ground.png");
    if (!groundImg.isNull()) {
        int tileW = groundImg.width();
        if(tileW > 0) {
            for (int x = 0; x < 4000; x += tileW) {
                QGraphicsPixmapItem* tile = new QGraphicsPixmapItem(groundImg);
                tile->setPixmap(groundImg.scaled(tileW, 180));
                tile->setPos(x, 540);
                tile->setZValue(-1);
                scene->addItem(tile);
            }
        }
    } else {
        Ground* greenFloor = new Ground(0, 540, 4000, 180);
        scene->addItem(greenFloor);
    }

    // Physics Ground (Invisible)
    Ground *physicsGround = new Ground(0, 540, 4000, 180);
    physicsGround->setOpacity(0);
    scene->addItem(physicsGround);

    // --- SHORTER PIPE ---
    // Changed Height to 40 (Short)
    // Floor is 540. Pipe is 40 tall. 540 - 40 = 500.
    Obstacle *pipe = new Obstacle(800, 500, 60, 40);
    scene->addItem(pipe);

    // Platforms
    Ground *plat1 = new Ground(500, 400, 200, 40);
    scene->addItem(plat1);
    Ground *plat2 = new Ground(1200, 350, 200, 40);
    scene->addItem(plat2);

    // Player
    player = new Player();
    player->setPos(100, 400);
    scene->addItem(player);

    // HUD
    scoreText = new QGraphicsTextItem("Score: " + QString::number(score));
    scoreText->setFont(QFont("arial", 24, QFont::Bold));
    scoreText->setDefaultTextColor(Qt::white);
    scene->addItem(scoreText);

    livesText = new QGraphicsTextItem("Lives: " + QString::number(player->getLives()));
    livesText->setFont(QFont("arial", 24, QFont::Bold));
    livesText->setDefaultTextColor(Qt::white);
    scene->addItem(livesText);

    // Enemy
    Enemy *e1 = new Enemy(600, 500, 300);
    scene->addItem(e1);
    enemies.append(e1);

    centerOn(player);
}
