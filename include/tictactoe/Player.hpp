#pragma once

#include "tictactoe/Board.hpp"
#include "tictactoe/Types.hpp"

#include <optional>
#include <string>

namespace tictactoe {

/**
 * @brief Abstract base class representing a Tic-Tac-Toe player.
 */
class Player {
public:
    Player(Mark symbol, std::string name);
    virtual ~Player() = default;

    /// @brief Returns the mark (X or O) assigned to this player.
    Mark symbol() const noexcept;

    /// @brief Returns the display name of this player.
    const std::string& name() const noexcept;

    /**
     * @brief Chooses the player's next move on @p board.
     * @return Selected position, or std::nullopt if a human player has not yet
     *         supplied an input move.
     */
    virtual std::optional<Position> chooseMove(const Board& board) const = 0;

    /// @brief Returns true if the player is controlled by human input.
    virtual bool isHuman() const noexcept = 0;

protected:
    Mark symbol_;
    std::string name_;
};

}  // namespace tictactoe
