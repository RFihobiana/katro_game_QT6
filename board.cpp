#include "board.h"

#include <utility>

class BoardData : public QSharedData
{
public:
};

Board::Board()
    : data(new BoardData)
{}

Board::Board(const Board &rhs)
    : data{rhs.data}
{}

Board::Board(Board &&rhs)
    : data{std::move(rhs.data)}
{}

Board &Board::operator=(const Board &rhs)
{
    if (this != &rhs)
        data = rhs.data;
    return *this;
}

Board &Board::operator=(Board &&rhs)
{
    if (this != &rhs)
        data = std::move(rhs.data);
    return *this;
}

Board::~Board() {}
