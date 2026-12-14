#pragma once

#include "tictactoe/Types.hpp"

#include <array>
#include <optional>
#include <vector>

namespace tictactoe {

/**
 * @brief Encapsulates the 3x3 Tic-Tac-Toe grid and enforces move validity.
 *
 * The internal grid cannot be mutated directly; all modifications go through
 * validated methods (`placeMark`, `placeMarkOrThrow`, `reset`).
 */
class Board {
public:
    static constexpr int kSize = 3;

    Board();

    /// @brief Clears all cells and resets the move count.
    void reset();

    /// @brief Returns true if @p pos lies within [0, 2] x [0, 2].
    bool isValidPosition(Position pos) const noexcept;

    /// @brief Returns true if @p pos is valid and currently unoccupied.
    bool isEmpty(Position pos) const noexcept;

    /**
     * @brief Attempts to place @p mark at @p pos.
     * @return true if the move was valid and applied; false otherwise.
     */
    bool placeMark(Position pos, Mark mark);

    /**
     * @brief Places @p mark at @p pos or throws InvalidMoveException on failure.
     * @throws InvalidMoveException if coordinates are out of range, mark is None,
     *         the cell is occupied, or the round has already ended.
     */
    void placeMarkOrThrow(Position pos, Mark mark);

    /**
     * @brief Returns the mark at @p pos.
     * @throws InvalidMoveException if @p pos is out of range.
     */
    Mark at(Position pos) const;

    /// @brief Returns all currently unoccupied coordinates in row-major order.
    std::vector<Position> availableMoves() const;

    /// @brief Returns true when all 9 cells are occupied.
    bool isFull() const noexcept;

    /// @brief Returns the number of marks placed so far.
    int moveCount() const noexcept;

    /// @brief Returns the winning mark (X or O), or Mark::None if no winner yet.
    Mark checkWinner() const noexcept;

    /// @brief Returns the 3 coordinates of the winning line, if a winner exists.
    std::optional<WinLine> winningLine() const noexcept;

    /// @brief Returns the current GameStatus (InProgress, XWon, OWon, or Draw).
    GameStatus status() const noexcept;

private:
    std::array<std::array<Mark, kSize>, kSize> grid_{};
    int moveCount_{0};
};

}  // namespace tictactoe
