#pragma once

#include "tictactoe/Strategy.hpp"

#include <optional>
#include <random>

namespace tictactoe {

/**
 * @brief Medium difficulty strategy: wins immediately if possible, blocks
 *        opponent's immediate win, otherwise prefers center or picks randomly.
 */
class MediumStrategy : public Strategy {
public:
    MediumStrategy();
    explicit MediumStrategy(unsigned int seed);

    Position selectMove(const Board& board, Mark aiMark) const override;
    std::string name() const override;

private:
    static std::optional<Position> findWinningMove(const Board& board, Mark mark);

    mutable std::mt19937 rng_;
};

}  // namespace tictactoe
