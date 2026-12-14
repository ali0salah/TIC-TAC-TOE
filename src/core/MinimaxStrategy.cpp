#include "tictactoe/MinimaxStrategy.hpp"

#include <algorithm>
#include <limits>
#include <vector>

namespace tictactoe {

Position MinimaxStrategy::selectMove(const Board& board, Mark aiMark) const {
    if (aiMark == Mark::None) {
        throw GameStateException("Computer player cannot use Mark::None.");
    }
    const std::vector<Position> moves = board.availableMoves();
    if (moves.empty() || board.status() != GameStatus::InProgress) {
        throw GameStateException("No available moves on the board.");
    }

    const Mark opponent = opponentMark(aiMark);
    int bestScore = std::numeric_limits<int>::min();
    Position bestMove = moves.front();
    int alpha = std::numeric_limits<int>::min();
    const int beta = std::numeric_limits<int>::max();

    for (const Position& pos : moves) {
        Board nextBoard = board;
        nextBoard.placeMark(pos, aiMark);
        const int score = minimax(nextBoard, 0, false, aiMark, opponent, alpha, beta);
        if (score > bestScore) {
            bestScore = score;
            bestMove = pos;
        }
        alpha = std::max(alpha, bestScore);
    }

    return bestMove;
}

int MinimaxStrategy::minimax(const Board& board,
                             int depth,
                             bool isMaximizing,
                             Mark aiMark,
                             Mark opponent,
                             int alpha,
                             int beta) {
    const Mark winner = board.checkWinner();
    if (winner == aiMark) {
        return 10 - depth;  // Prefer faster wins
    }
    if (winner == opponent) {
        return depth - 10;  // Prefer slower losses
    }
    if (board.isFull()) {
        return 0;  // Draw
    }

    const std::vector<Position> moves = board.availableMoves();
    if (isMaximizing) {
        int best = std::numeric_limits<int>::min();
        for (const Position& pos : moves) {
            Board nextBoard = board;
            nextBoard.placeMark(pos, aiMark);
            best = std::max(best, minimax(nextBoard, depth + 1, false, aiMark, opponent, alpha, beta));
            alpha = std::max(alpha, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const Position& pos : moves) {
            Board nextBoard = board;
            nextBoard.placeMark(pos, opponent);
            best = std::min(best, minimax(nextBoard, depth + 1, true, aiMark, opponent, alpha, beta));
            beta = std::min(beta, best);
            if (beta <= alpha) {
                break;
            }
        }
        return best;
    }
}

std::string MinimaxStrategy::name() const {
    return "Hard (Minimax)";
}

}  // namespace tictactoe
