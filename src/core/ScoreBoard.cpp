#include "tictactoe/ScoreBoard.hpp"

namespace tictactoe {

void ScoreBoard::recordResult(GameStatus status, Mark player1Mark) noexcept {
    if (status == GameStatus::Draw) {
        ++draws_;
        return;
    }
    if (status == GameStatus::XWon) {
        if (player1Mark == Mark::X) {
            ++player1Wins_;
        } else {
            ++player2Wins_;
        }
    } else if (status == GameStatus::OWon) {
        if (player1Mark == Mark::O) {
            ++player1Wins_;
        } else {
            ++player2Wins_;
        }
    }
}

void ScoreBoard::reset() noexcept {
    player1Wins_ = 0;
    player2Wins_ = 0;
    draws_ = 0;
}

int ScoreBoard::player1Wins() const noexcept {
    return player1Wins_;
}

int ScoreBoard::player2Wins() const noexcept {
    return player2Wins_;
}

int ScoreBoard::draws() const noexcept {
    return draws_;
}

}  // namespace tictactoe
