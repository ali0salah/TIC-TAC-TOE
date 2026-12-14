#pragma once

#include <stdexcept>
#include <string>

namespace tictactoe {

/// @brief Represents the mark placed inside a board cell.
enum class Mark {
    None,
    X,
    O
};

/// @brief Returns the opposite mark (X -> O, O -> X, None -> None).
constexpr Mark opponentMark(Mark mark) noexcept {
    switch (mark) {
        case Mark::X:
            return Mark::O;
        case Mark::O:
            return Mark::X;
        case Mark::None:
        default:
            return Mark::None;
    }
}

/// @brief Converts a Mark to a human-readable single-character string.
inline std::string markToString(Mark mark) {
    switch (mark) {
        case Mark::X:
            return "X";
        case Mark::O:
            return "O";
        case Mark::None:
        default:
            return " ";
    }
}

/// @brief Supported game modes.
enum class GameMode {
    PlayerVsPlayer,
    PlayerVsComputer
};

/// @brief Difficulty levels for the computer opponent.
enum class Difficulty {
    Easy,
    Medium,
    Hard
};

/// @brief Outcome or current state of a round.
enum class GameStatus {
    InProgress,
    XWon,
    OWon,
    Draw
};

/// @brief Zero-based coordinates on the 3x3 board.
struct Position {
    int row = -1;
    int col = -1;

    constexpr bool isValid() const noexcept {
        return row >= 0 && row < 3 && col >= 0 && col < 3;
    }

    constexpr bool operator==(const Position& other) const noexcept {
        return row == other.row && col == other.col;
    }

    constexpr bool operator!=(const Position& other) const noexcept {
        return !(*this == other);
    }
};

/// @brief Three aligned coordinates forming a winning line.
struct WinLine {
    Position start;
    Position middle;
    Position end;
};

/// @brief Exception thrown when an illegal board move is attempted.
class InvalidMoveException : public std::runtime_error {
public:
    explicit InvalidMoveException(const std::string& message)
        : std::runtime_error(message) {}
};

/// @brief Exception thrown when an operation is invalid for the current game state.
class GameStateException : public std::runtime_error {
public:
    explicit GameStateException(const std::string& message)
        : std::runtime_error(message) {}
};

}  // namespace tictactoe
