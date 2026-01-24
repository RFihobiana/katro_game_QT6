#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <QObject>
#include <QVector>

class GameEngine : public QObject
{
    Q_OBJECT
public:
    explicit GameEngine(QObject *parent = nullptr);

    void initializeGame();
    bool playTurn(int playerIndex, int row, int col);
    int getCellValue(int playerIndex, int row, int col) const;

    int getCurrentPlayer() const;

    QString getPlayerName(int index) const;
    bool isGameOver() const;

    void setPlayerNames(const QString& player1, const QString& player2);

signals:
    void boardChanged();
    void gameOver(int winnerIndex);

private:
    QVector<QVector<QVector<int>>> boards; // [joueur][row][col]
    int currentPlayer;
    QString playerNames[2];

    bool distributeSeeds(int playerIndex, int startRow, int startCol);
    int collectOpponentSeeds(int playerIndex, int row, int col);
};

#endif // GAMEENGINE_H
