#pragma once

#include "tictactoe/Board.hpp"
#include "tictactoe/Types.hpp"

#include <string>

namespace tictactoe {

/**
 * @brief Abstract Strategy interface for computer move selection (Strategy Pattern).
 */
class Strategy {
public:
    virtual ~Strategy() = default;

    /**
     * @brief Selects the next move for @p aiMark on the given @p board.
     * @throws GameStateException if no legal moves exist or @p aiMark is None.
     */
    virtual Position selectMove(const Board& board, Mark aiMark) const = 0;

    /// @brief Returns the human-readable name of this strategy.
    virtual std::string name() const = 0;
};

}  // namespace tictactoe
