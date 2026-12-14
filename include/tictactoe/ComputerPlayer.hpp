#pragma once

#include "tictactoe/Player.hpp"
#include "tictactoe/Strategy.hpp"

#include <memory>

namespace tictactoe {

/**
 * @brief Computer-controlled player delegating move selection to an interchangeable Strategy.
 */
class ComputerPlayer : public Player {
public:
    ComputerPlayer(Mark symbol, std::string name, std::unique_ptr<Strategy> strategy);

    /// @brief Replaces the active AI strategy at runtime without altering ComputerPlayer.
    void setStrategy(std::unique_ptr<Strategy> strategy);

    /// @brief Returns the name of the active strategy.
    std::string strategyName() const;

    std::optional<Position> chooseMove(const Board& board) const override;
    bool isHuman() const noexcept override;

private:
    std::unique_ptr<Strategy> strategy_;
};

}  // namespace tictactoe
