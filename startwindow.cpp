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

    // Open the game window
    Game *game = new Game();
    game->show();
}
