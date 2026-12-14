#include "tictactoe/ComputerPlayer.hpp"

#include <stdexcept>
#include <utility>

namespace tictactoe {

ComputerPlayer::ComputerPlayer(Mark symbol, std::string name, std::unique_ptr<Strategy> strategy)
    : Player(symbol, std::move(name)), strategy_(std::move(strategy)) {
    if (!strategy_) {
        throw std::invalid_argument("ComputerPlayer requires a non-null Strategy.");
    }
}

void ComputerPlayer::setStrategy(std::unique_ptr<Strategy> strategy) {
    if (!strategy) {
        throw std::invalid_argument("Strategy cannot be null.");
    }
    strategy_ = std::move(strategy);
}

std::string ComputerPlayer::strategyName() const {
    return strategy_->name();
}

std::optional<Position> ComputerPlayer::chooseMove(const Board& board) const {
    return strategy_->selectMove(board, symbol_);
}

bool ComputerPlayer::isHuman() const noexcept {
    return false;
}

}  // namespace tictactoe
