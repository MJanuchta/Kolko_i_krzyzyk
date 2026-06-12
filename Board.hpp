#ifndef BOARD_HPP
#define BOARD_HPP

#include <vector>
#include <utility>

class Board {
private:
    int n;
    int m;
    std::vector<std::vector<char>> grid;

public:
    Board(int size, int winCondition);
    void draw() const;
    bool makeMove(int row, int col, char player);
    void undoMove(int row, int col);
    bool checkWin(char player) const;
    bool isFull() const;
    int getSize() const { return n; }
    int getWinCondition() const { return m; }
    char getCell(int row, int col) const;
    std::vector<std::pair<int, int>> getAvailableMoves() const;
};

#endif