#include "tictactoe/HumanPlayer.hpp"

#include <utility>

namespace tictactoe {

HumanPlayer::HumanPlayer(Mark symbol, std::string name)
    : Player(symbol, std::move(name)) {}

void HumanPlayer::setPendingMove(Position pos) {
    pendingMove_ = pos;
}

void HumanPlayer::clearPendingMove() noexcept {
    pendingMove_.reset();
}

std::optional<Position> HumanPlayer::chooseMove(const Board& /*board*/) const {
    if (!pendingMove_.has_value()) {
        return std::nullopt;
    }
    const Position selected = *pendingMove_;
    pendingMove_.reset();
    return selected;
}

bool HumanPlayer::isHuman() const noexcept {
    return true;
}

}  // namespace tictactoe
