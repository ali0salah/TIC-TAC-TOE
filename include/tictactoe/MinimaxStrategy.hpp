#pragma once

#include "tictactoe/Strategy.hpp"

namespace tictactoe {

/**
 * @brief Hard difficulty strategy using depth-scored Minimax with alpha-beta pruning.
 *
 * Unbeatable: always wins if possible and at worst forces a draw against optimal play.
 */
class MinimaxStrategy : public Strategy {
public:
    Position selectMove(const Board& board, Mark aiMark) const override;
    std::string name() const override;

private:
    static int minimax(const Board& board,
                       int depth,
                       bool isMaximizing,
                       Mark aiMark,
                       Mark opponent,
                       int alpha,
                       int beta);
};

}  // namespace tictactoe
