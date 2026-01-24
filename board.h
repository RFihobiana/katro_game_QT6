#ifndef BOARD_H
#define BOARD_H

#include <QMainWindow>
#include <QObject>
#include <QSharedDataPointer>
#include <QWidget>

class BoardData;

class Board
{
    Q_OBJECT
public:
    Board();
    Board(const Board &);
    Board(Board &&);
    Board &operator=(const Board &);
    Board &operator=(Board &&);
    ~Board();

private:
    QSharedDataPointer<BoardData> data;
};

#endif // BOARD_H
