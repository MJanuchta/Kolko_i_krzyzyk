#ifndef AIPLAYER_HPP
#define AIPLAYER_HPP

#include "Board.hpp"
#include <utility>

class AIPlayer {
private:
    char aiSymbol;
    char humanSymbol;
    int maxDepth;

    int minimax(Board& board, int depth, bool isMaximizing, int alpha, int beta);
    int evaluateBoard(const Board& board) const;

public:
    AIPlayer(char aiSymbol, int maxDepth = 6);
    std::pair<int, int> getBestMove(Board& board);
};

#endif