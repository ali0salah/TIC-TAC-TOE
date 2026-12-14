#include "tictactoe/MediumStrategy.hpp"

#include <vector>

namespace tictactoe {

MediumStrategy::MediumStrategy() : rng_(std::random_device{}()) {}

MediumStrategy::MediumStrategy(unsigned int seed) : rng_(seed) {}

std::optional<Position> MediumStrategy::findWinningMove(const Board& board, Mark mark) {
    for (const Position& pos : board.availableMoves()) {
        Board simulated = board;
        simulated.placeMark(pos, mark);
        if (simulated.checkWinner() == mark) {
            return pos;
        }
    }
    return std::nullopt;
}

Position MediumStrategy::selectMove(const Board& board, Mark aiMark) const {
    if (aiMark == Mark::None) {
        throw GameStateException("Computer player cannot use Mark::None.");
    }
    const std::vector<Position> moves = board.availableMoves();
    if (moves.empty() || board.status() != GameStatus::InProgress) {
        throw GameStateException("No available moves on the board.");
    }

    // 1. Take an immediate winning move if available.
    if (const auto winMove = findWinningMove(board, aiMark); winMove.has_value()) {
        return *winMove;
    }

    // 2. Block the opponent's immediate winning move if present.
    const Mark opponent = opponentMark(aiMark);
    if (const auto blockMove = findWinningMove(board, opponent); blockMove.has_value()) {
        return *blockMove;
    }

    // 3. Take the center cell if it is free.
    const Position center{1, 1};
    if (board.isEmpty(center)) {
        return center;
    }

    // 4. Otherwise choose randomly among remaining empty cells.
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng_)];
}

std::string MediumStrategy::name() const {
    return "Medium (Tactical)";
}

}  // namespace tictactoe
