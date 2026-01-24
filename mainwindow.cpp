#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include "gameengine.h"
#include <QStackedWidget>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->stackedWidget->setCurrentIndex(0);
    //ui->stackedWidget->setStyleSheet("QWidget { background-image:url(:/images/background.PNG) }");

    connect(&gameEngine, &GameEngine::boardChanged,this,&MainWindow::updateUI);
    connect(&gameEngine,&GameEngine::gameOver,this,&MainWindow::handleGameOver);

    initializeGameUI();

}

void MainWindow::initializeGameUI(){
    setupTable(ui->player1table);
    setupTable(ui->player2table);
}

void MainWindow::setupTable(QTableWidget *table){
    table->setRowCount(2);
    table->setColumnCount(8);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setVisible(false);

    for(int row = 0; row < 2 ; ++row){
        for(int col = 0 ; col < 8 ; ++col){
            QTableWidgetItem *item = new QTableWidgetItem();
            item->setTextAlignment(Qt::AlignCenter);
            table->setItem(row,col, item);
        }
    }

}

void MainWindow::on_startButton_clicked()
{
    QString player1name = ui->lineEdit->text();
    QString player2name = ui->lineEdit_2->text();

    if(player1name.isEmpty() || player2name.isEmpty()){
        QMessageBox::warning(this, "Erreur", "Veuilez entrer les noms des deux joueurs");
        return;
    }
    gameEngine.setPlayerNames(player1name, player2name);
    gameEngine.initializeGame();

    ui->player1nameLabel->setText(player1name);
    ui->player2nameLabel->setText(player2name);
    int nextIndex = (ui->stackedWidget->currentIndex()+1)%ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(nextIndex);
    updateUI();
}


void MainWindow::on_commandLinkButton_2_clicked()
{
    int nextIndex = (ui->stackedWidget->currentIndex()-1)%ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(nextIndex);

}

void MainWindow::onCellClicked(int row, int column)
{
    QTableWidget *senderTable = qobject_cast<QTableWidget*>(sender());
    int playerIndex = (senderTable == ui->player1table) ? 0 : 1;

    if(playerIndex == gameEngine.getCurrentPlayer()) {
        bool validMove = gameEngine.playTurn(playerIndex, row, column);

        if(!validMove) {
            QMessageBox::information(this, "Coup invalide", "Veuillez choisir une case valide");
        }
    }
    updateUI();
}

void MainWindow::updateUI()
{
    // Mettre à jour les tables
    for(int player = 0; player < 2; ++player) {
        QTableWidget *table = (player == 0) ? ui->player1table : ui->player2table;

        for(int row = 0; row < 2; ++row) {
            for(int col = 0; col < 8; ++col) {
                int value = gameEngine.getCellValue(player, row, col);
                QTableWidgetItem *item = table->item(row, col);
                item->setText(QString::number(value));

                // Style conditionnel
                if(value == 0) {
                    item->setBackground(Qt::lightGray);
                } else {
                    item->setBackground(Qt::white);
                }
            }
        }
    }

    int currentPlayer = gameEngine.getCurrentPlayer();
    ui->currentPlayerLabel->setText(QString("Tour de : %1").arg(gameEngine.getPlayerName(currentPlayer)));
}

void MainWindow::handleGameOver(int winnerIndex)
{
    QString winnerName = gameEngine.getPlayerName(winnerIndex);
    QMessageBox::information(this, "Fin du jeu", QString("%1 a gagné la partie!").arg(winnerName));

    ui->stackedWidget->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}




void MainWindow::on_player1table_cellClicked(int row, int column)
{
    QTableWidget *senderTable = qobject_cast<QTableWidget*>(sender());
    int playerIndex = (senderTable == ui->player1table) ? 0 : 1;

    if(playerIndex == gameEngine.getCurrentPlayer()) {
        bool validMove = gameEngine.playTurn(playerIndex, row, column);

        if(!validMove) {
            QMessageBox::information(this, "Coup invalide", "Veuillez choisir une case valide");
        }
    }
    updateUI();
}

void MainWindow::on_player2table_cellClicked(int row, int column)
{
    QTableWidget *senderTable = qobject_cast<QTableWidget*>(sender());
    int playerIndex = (senderTable == ui->player1table) ? 0 : 1;

    if(playerIndex == gameEngine.getCurrentPlayer()) {
        bool validMove = gameEngine.playTurn(playerIndex, row, column);

        if(!validMove) {
            QMessageBox::information(this, "Coup invalide", "Veuillez choisir une case valide");
        }
    }
    updateUI();
}

