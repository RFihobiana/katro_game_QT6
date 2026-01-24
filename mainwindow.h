#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include "gameengine.h"
#include <QTableWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


private slots:
    void on_startButton_clicked();
    void onCellClicked(int row, int col);
    void updateUI();
    void on_commandLinkButton_2_clicked();
    void handleGameOver(int winnerIndex);

    void on_player1table_cellClicked(int row, int column);

    void on_player2table_cellClicked(int row, int column);

private:
    Ui::MainWindow *ui;
    void initializeGameUI();
    void setupTable(QTableWidget *table);
    GameEngine gameEngine;
};

#endif // MAINWINDOW_H
