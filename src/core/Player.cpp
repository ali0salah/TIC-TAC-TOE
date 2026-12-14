#include "tictactoe/Player.hpp"

#include <stdexcept>
#include <utility>

namespace tictactoe {

Player::Player(Mark symbol, std::string name)
    : symbol_(symbol), name_(std::move(name)) {
    if (symbol_ == Mark::None) {
        throw std::invalid_argument("Player must be assigned either Mark::X or Mark::O.");
    }
}

Mark Player::symbol() const noexcept {
    return symbol_;
}

const std::string& Player::name() const noexcept {
    return name_;
}

}  // namespace tictactoe
