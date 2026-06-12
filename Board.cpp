#include "Board.hpp"
#include <iostream>

Board::Board(int size, int winCondition) : n(size), m(winCondition), grid(size, std::vector<char>(size, ' ')) {}

void Board::draw() const {
    std::cout << "\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << " " << grid[i][j] << " ";
            if (j < n - 1) std::cout << "|";
        }
        std::cout << "\n";
        if (i < n - 1) {
            for (int j = 0; j < n; ++j) {
                std::cout << "---";
                if (j < n - 1) std::cout << "+";
            }
            std::cout << "\n";
        }
    }
    std::cout << "\n";
}

bool Board::makeMove(int row, int col, char player) {
    if (row < 0 || row >= n || col < 0 || col >= n || grid[row][col] != ' ') {
        return false;
    }
    grid[row][col] = player;
    return true;
}

void Board::undoMove(int row, int col) {
    if (row >= 0 && row < n && col >= 0 && col < n) {
        grid[row][col] = ' ';
    }
}

char Board::getCell(int row, int col) const {
    return grid[row][col];
}

std::vector<std::pair<int, int>> Board::getAvailableMoves() const {
    std::vector<std::pair<int, int>> moves;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] == ' ') {
                moves.push_back({ i, j });
            }
        }
    }
    return moves;
}

bool Board::checkWin(char player) const {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (grid[i][j] != player) continue;

            if (j + m <= n) {
                bool win = true;
                for (int k = 1; k < m; ++k) if (grid[i][j + k] != player) win = false;
                if (win) return true;
            }
            if (i + m <= n) {
                bool win = true;
                for (int k = 1; k < m; ++k) if (grid[i + k][j] != player) win = false;
                if (win) return true;
            }
            if (i + m <= n && j + m <= n) {
                bool win = true;
                for (int k = 1; k < m; ++k) if (grid[i + k][j + k] != player) win = false;
                if (win) return true;
            }
            if (i + m <= n && j - m + 1 >= 0) {
                bool win = true;
                for (int k = 1; k < m; ++k) if (grid[i + k][j - k] != player) win = false;
                if (win) return true;
            }
        }
    }
    return false;
}

bool Board::isFull() const {
    for (const auto& row : grid) {
        for (char cell : row) {
            if (cell == ' ') return false;
        }
    }
    return true;
}