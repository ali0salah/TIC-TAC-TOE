#include "tictactoe/RandomStrategy.hpp"

#include <vector>

namespace tictactoe {

RandomStrategy::RandomStrategy() : rng_(std::random_device{}()) {}

RandomStrategy::RandomStrategy(unsigned int seed) : rng_(seed) {}

Position RandomStrategy::selectMove(const Board& board, Mark aiMark) const {
    if (aiMark == Mark::None) {
        throw GameStateException("Computer player cannot use Mark::None.");
    }
    const std::vector<Position> moves = board.availableMoves();
    if (moves.empty() || board.status() != GameStatus::InProgress) {
        throw GameStateException("No available moves on the board.");
    }
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng_)];
}

std::string RandomStrategy::name() const {
    return "Easy (Random)";
}

}  // namespace tictactoe
