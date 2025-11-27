#include "startwindow.h"
#include "ui_startwindow.h"
#include "game.h"

StartWindow::StartWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::StartWindow)
{
    ui->setupUi(this);
}

StartWindow::~StartWindow()
{
    delete ui;
}

void StartWindow::on_startButton_clicked()
{
    // Hide the start window
    this->hide();

    // Create the game
    Game *game = new Game();
    game->show();

    // !!! ADD THIS LINE !!!
    // This forces the game window to listen to the keyboard immediately
    game->setFocus();
}
