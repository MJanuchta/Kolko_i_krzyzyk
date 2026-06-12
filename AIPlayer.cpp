#include "AIPlayer.hpp"
#include <limits>
#include <algorithm>
#include <cmath>

AIPlayer::AIPlayer(char aiSymbol, int maxDepth) : aiSymbol(aiSymbol), maxDepth(maxDepth) {
    humanSymbol = (aiSymbol == 'X') ? 'O' : 'X';
}

int AIPlayer::evaluateBoard(const Board& board) const {
    if (board.checkWin(aiSymbol)) return 1000000;
    if (board.checkWin(humanSymbol)) return -1000000;
    if (board.isFull()) return 0;

    int n = board.getSize();
    int m = board.getWinCondition();
    int heuristicScore = 0;

    auto scoreSequence = [](int aiCount, int humanCount) {
        if (aiCount > 0 && humanCount == 0) {
            return static_cast<int>(std::pow(10, aiCount));
        }
        if (humanCount > 0 && aiCount == 0) {
            return -static_cast<int>(std::pow(10, humanCount + 1));
        }
        return 0;
        };

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {

            if (j + m <= n) {
                int aiCount = 0, humanCount = 0;
                for (int k = 0; k < m; ++k) {
                    char c = board.getCell(i, j + k);
                    if (c == aiSymbol) aiCount++;
                    else if (c == humanSymbol) humanCount++;
                }
                heuristicScore += scoreSequence(aiCount, humanCount);
            }

            if (i + m <= n) {
                int aiCount = 0, humanCount = 0;
                for (int k = 0; k < m; ++k) {
                    char c = board.getCell(i + k, j);
                    if (c == aiSymbol) aiCount++;
                    else if (c == humanSymbol) humanCount++;
                }
                heuristicScore += scoreSequence(aiCount, humanCount);
            }

            if (i + m <= n && j + m <= n) {
                int aiCount = 0, humanCount = 0;
                for (int k = 0; k < m; ++k) {
                    char c = board.getCell(i + k, j + k);
                    if (c == aiSymbol) aiCount++;
                    else if (c == humanSymbol) humanCount++;
                }
                heuristicScore += scoreSequence(aiCount, humanCount);
            }

            if (i + m <= n && j - m + 1 >= 0) {
                int aiCount = 0, humanCount = 0;
                for (int k = 0; k < m; ++k) {
                    char c = board.getCell(i + k, j - k);
                    if (c == aiSymbol) aiCount++;
                    else if (c == humanSymbol) humanCount++;
                }
                heuristicScore += scoreSequence(aiCount, humanCount);
            }

            if (board.getCell(i, j) == aiSymbol) {
                heuristicScore += (n / 2 - std::abs(i - n / 2)) + (n / 2 - std::abs(j - n / 2));
            }
            else if (board.getCell(i, j) == humanSymbol) {
                heuristicScore -= (n / 2 - std::abs(i - n / 2)) + (n / 2 - std::abs(j - n / 2));
            }
        }
    }

    return heuristicScore;
}

int AIPlayer::minimax(Board& board, int depth, bool isMaximizing, int alpha, int beta) {
    if (board.checkWin(aiSymbol)) return 1000000 - depth;
    if (board.checkWin(humanSymbol)) return -1000000 + depth;
    if (board.isFull()) return 0;

    if (depth >= maxDepth) {
        return evaluateBoard(board);
    }

    std::vector<std::pair<int, int>> availableMoves = board.getAvailableMoves();

    if (isMaximizing) {
        int bestScore = std::numeric_limits<int>::min();
        for (const auto& move : availableMoves) {
            board.makeMove(move.first, move.second, aiSymbol);
            int currentScore = minimax(board, depth + 1, false, alpha, beta);
            board.undoMove(move.first, move.second);

            bestScore = std::max(bestScore, currentScore);
            alpha = std::max(alpha, bestScore);
            if (beta <= alpha) break;
        }
        return bestScore;
    }
    else {
        int bestScore = std::numeric_limits<int>::max();
        for (const auto& move : availableMoves) {
            board.makeMove(move.first, move.second, humanSymbol);
            int currentScore = minimax(board, depth + 1, true, alpha, beta);
            board.undoMove(move.first, move.second);

            bestScore = std::min(bestScore, currentScore);
            beta = std::min(beta, bestScore);
            if (beta <= alpha) break;
        }
        return bestScore;
    }
}

std::pair<int, int> AIPlayer::getBestMove(Board& board) {
    int bestScore = std::numeric_limits<int>::min();
    std::pair<int, int> bestMove = { -1, -1 };

    std::vector<std::pair<int, int>> availableMoves = board.getAvailableMoves();

    for (const auto& move : availableMoves) {
        board.makeMove(move.first, move.second, aiSymbol);
        int moveScore = minimax(board, 0, false, std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
        board.undoMove(move.first, move.second);

        if (moveScore > bestScore) {
            bestScore = moveScore;
            bestMove = move;
        }
    }
    return bestMove;
}