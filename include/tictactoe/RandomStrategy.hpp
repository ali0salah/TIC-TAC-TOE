#pragma once

#include "tictactoe/Strategy.hpp"

#include <random>

namespace tictactoe {

/**
 * @brief Easy difficulty strategy that chooses a random available cell.
 */
class RandomStrategy : public Strategy {
public:
    RandomStrategy();
    explicit RandomStrategy(unsigned int seed);

    Position selectMove(const Board& board, Mark aiMark) const override;
    std::string name() const override;

private:
    mutable std::mt19937 rng_;
};

}  // namespace tictactoe
