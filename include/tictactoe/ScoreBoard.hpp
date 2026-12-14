#pragma once

#include "tictactoe/Types.hpp"

namespace tictactoe {

/**
 * @brief Tracks wins for Player 1, Player 2 (or Computer), and draws across rounds.
 */
class ScoreBoard {
public:
    void recordResult(GameStatus status, Mark player1Mark) noexcept;
    void reset() noexcept;

    int player1Wins() const noexcept;
    int player2Wins() const noexcept;
    int draws() const noexcept;

private:
    int player1Wins_{0};
    int player2Wins_{0};
    int draws_{0};
};

}  // namespace tictactoe
