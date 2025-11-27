#include "game.h"
#include "ground.h"
#include "obstacle.h"
#include "enemy.h"
#include <QKeyEvent>
#include <QFont>
#include <QBrush>
#include <QColor>

Game::Game(QWidget *parent)
    : QGraphicsView(parent), score(0), gameStarted(false), gameOver(false)
{
    // 1. Setup Scene
    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 4000, 600);
    setScene(scene);

    // Set Background to Sky Blue
    scene->setBackgroundBrush(QBrush(QColor(135, 206, 235)));

    // 2. Camera Setup (The Critical Fix)
    // Turn off scrollbars
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFixedSize(800, 600);

    // Force the camera to look at the top-left corner (0,0) where the text is!
    centerOn(0, 0);

    // 3. Create Start Message
    // We use Black text just to be 100% sure you can see it against the blue
    messageText = new QGraphicsTextItem("Press SPACE to Start Level 1");
    QFont titleFont("arial", 30);
    messageText->setFont(titleFont);
    messageText->setDefaultTextColor(Qt::black);

    // Position it clearly within the 800x600 window view
    // x=150, y=250 is near the middle-left of the screen
    messageText->setPos(150, 250);
    scene->addItem(messageText);

    // 4. Initialize HUD (Score & Lives)
    scoreText = new QGraphicsTextItem("Score: 0");
    scoreText->setFont(QFont("arial", 16));
    scoreText->setDefaultTextColor(Qt::black); // Black for visibility
    scoreText->setPos(10, 10);
    scene->addItem(scoreText);

    livesText = new QGraphicsTextItem("Lives: 3");
    livesText->setFont(QFont("arial", 16));
    livesText->setDefaultTextColor(Qt::black); // Black for visibility
    livesText->setPos(10, 40);
    scene->addItem(livesText);

    // 5. Timer Setup
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Game::updateGame);

    // IMPORTANT: We do NOT call resetLevel() here.
    // If we did, it would delete the messageText we just created.
}

void Game::keyPressEvent(QKeyEvent *event)
{
    // CASE 1: Game hasn't started yet
    if (!gameStarted) {
        if (event->key() == Qt::Key_Space) {
            // Remove the start message
            if(messageText) {
                scene->removeItem(messageText);
                delete messageText;
                messageText = nullptr;
            }

            // Start the actual game
            gameStarted = true;
            resetLevel();
            timer->start(16); // Start the game loop
        }
        return;
    }

    // CASE 2: Game Over (Restart Logic)
    if (gameOver) {
        if(event->key() == Qt::Key_R) {
            gameOver = false;
            score = 0;
            resetLevel();
            timer->start(16); // Restart the game loop
        }
        return;
    }

    // CASE 3: Normal Gameplay Inputs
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

    // 1. Physics & Logic
    if(player) player->applyGravity();

    // 2. Move Enemies
    for(auto *enemy : enemies) {
        enemy->updatePosition();
    }

    // 3. Camera Follow (Scrolling)
    if(player) centerOn(player);

    // 4. Update HUD
    updateHUD();

    // 5. Check Game Over (Lives == 0)
    if (player && player->getLives() <= 0) {
        if(messageText == nullptr || messageText->scene() == nullptr) {
            messageText = new QGraphicsTextItem("GAME OVER! Press R to Restart");
            messageText->setFont(QFont("arial", 30));
            messageText->setDefaultTextColor(Qt::red);
            messageText->setPos(player->x() - 200, 250);
            scene->addItem(messageText);
        }
        gameOver = true;
        timer->stop();
    }

    // 6. Check Level Complete (Reached end of map)
    if (player && player->x() > 3800) {
        if(messageText == nullptr || messageText->scene() == nullptr) {
            messageText = new QGraphicsTextItem("Level 1 Complete!");
            messageText->setFont(QFont("arial", 30));
            messageText->setDefaultTextColor(Qt::green);
            messageText->setPos(player->x() - 100, 250);
            scene->addItem(messageText);
        }
        gameOver = true;
        timer->stop();
    }
}

void Game::updateHUD()
{
    // HUD must move with the camera to remain visible
    QPointF viewTopLeft = mapToScene(0, 0); // Get the top-left of the CAMERA, not the level

    if(scoreText) {
        // Position relative to camera view
        scoreText->setPos(viewTopLeft.x() + 10, viewTopLeft.y() + 10);
        scoreText->setPlainText(QString("Score: ") + QString::number(score));
    }

    if(livesText) {
        livesText->setPos(viewTopLeft.x() + 10, viewTopLeft.y() + 40);
        if(player) livesText->setPlainText(QString("Lives: ") + QString::number(player->getLives()));
    }
}

void Game::resetLevel()
{
    // 1. Clear the scene
    scene->clear();
    enemies.clear();
    messageText = nullptr;

    // 2. Re-create the Player
    player = new Player();
    player->setPos(100, 510);
    scene->addItem(player);

    // 3. Re-create the HUD items
    scoreText = new QGraphicsTextItem("Score: " + QString::number(score));
    scoreText->setFont(QFont("arial", 16));
    scoreText->setDefaultTextColor(Qt::black); // Keep HUD visible
    scene->addItem(scoreText);

    livesText = new QGraphicsTextItem("Lives: " + QString::number(player->getLives()));
    livesText->setFont(QFont("arial", 16));
    livesText->setDefaultTextColor(Qt::black);
    scene->addItem(livesText);

    // --- LEVEL 1 DESIGN ---
    Ground *ground = new Ground(0, 560, 4000, 40);
    scene->addItem(ground);

    Obstacle *spike = new Obstacle(800, 520, 50, 40);
    scene->addItem(spike);

    Ground *plat1 = new Ground(500, 400, 200, 20);
    scene->addItem(plat1);

    Ground *plat2 = new Ground(1200, 350, 200, 20);
    scene->addItem(plat2);

    Enemy *e1 = new Enemy(600, 520, 300);
    scene->addItem(e1);
    enemies.append(e1);

    Enemy *e2 = new Enemy(1250, 310, 100);
    scene->addItem(e2);
    enemies.append(e2);

    // Once level is built, center on player to start
    centerOn(player);
}
