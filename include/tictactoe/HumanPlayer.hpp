#pragma once

#include "tictactoe/Player.hpp"

#include <optional>

namespace tictactoe {

/**
 * @brief Human player whose move is supplied asynchronously via UI clicks or test input.
 */
class HumanPlayer : public Player {
public:
    HumanPlayer(Mark symbol, std::string name);

    /// @brief Supplies the next board coordinate chosen by the human user.
    void setPendingMove(Position pos);

    /// @brief Clears any buffered move.
    void clearPendingMove() noexcept;

    std::optional<Position> chooseMove(const Board& board) const override;
    bool isHuman() const noexcept override;

private:
    mutable std::optional<Position> pendingMove_;
};

}  // namespace tictactoe
