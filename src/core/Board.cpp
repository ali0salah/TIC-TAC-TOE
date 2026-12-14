#include "tictactoe/Board.hpp"

#include <sstream>

namespace tictactoe {

namespace {

constexpr std::array<WinLine, 8> kWinningLines = {{
    // Rows
    {{0, 0}, {0, 1}, {0, 2}},
    {{1, 0}, {1, 1}, {1, 2}},
    {{2, 0}, {2, 1}, {2, 2}},
    // Columns
    {{0, 0}, {1, 0}, {2, 0}},
    {{0, 1}, {1, 1}, {2, 1}},
    {{0, 2}, {1, 2}, {2, 2}},
    // Diagonals
    {{0, 0}, {1, 1}, {2, 2}},
    {{0, 2}, {1, 1}, {2, 0}},
}};

}  // namespace

Board::Board() {
    reset();
}

void Board::reset() {
    for (auto& row : grid_) {
        row.fill(Mark::None);
    }
    moveCount_ = 0;
}

bool Board::isValidPosition(Position pos) const noexcept {
    return pos.isValid();
}

bool Board::isEmpty(Position pos) const noexcept {
    if (!isValidPosition(pos)) {
        return false;
    }
    return grid_[pos.row][pos.col] == Mark::None;
}

bool Board::placeMark(Position pos, Mark mark) {
    if (!isValidPosition(pos) || mark == Mark::None || !isEmpty(pos)) {
        return false;
    }
    if (status() != GameStatus::InProgress) {
        return false;
    }
    grid_[pos.row][pos.col] = mark;
    ++moveCount_;
    return true;
}

void Board::placeMarkOrThrow(Position pos, Mark mark) {
    if (!isValidPosition(pos)) {
        std::ostringstream oss;
        oss << "Position (" << pos.row << ", " << pos.col << ") is out of bounds.";
        throw InvalidMoveException(oss.str());
    }
    if (mark == Mark::None) {
        throw InvalidMoveException("Cannot place Mark::None on the board.");
    }
    if (status() != GameStatus::InProgress) {
        throw InvalidMoveException("Cannot place a mark after the round has ended.");
    }
    if (!isEmpty(pos)) {
        std::ostringstream oss;
        oss << "Cell (" << pos.row << ", " << pos.col << ") is already occupied.";
        throw InvalidMoveException(oss.str());
    }
    grid_[pos.row][pos.col] = mark;
    ++moveCount_;
}

Mark Board::at(Position pos) const {
    if (!isValidPosition(pos)) {
        std::ostringstream oss;
        oss << "Position (" << pos.row << ", " << pos.col << ") is out of bounds.";
        throw InvalidMoveException(oss.str());
    }
    return grid_[pos.row][pos.col];
}

std::vector<Position> Board::availableMoves() const {
    std::vector<Position> moves;
    moves.reserve(kSize * kSize - moveCount_);
    for (int r = 0; r < kSize; ++r) {
        for (int c = 0; c < kSize; ++c) {
            if (grid_[r][c] == Mark::None) {
                moves.push_back({r, c});
            }
        }
    }
    return moves;
}

bool Board::isFull() const noexcept {
    return moveCount_ >= kSize * kSize;
}

int Board::moveCount() const noexcept {
    return moveCount_;
}

std::optional<WinLine> Board::winningLine() const noexcept {
    for (const auto& line : kWinningLines) {
        const Mark a = grid_[line.start.row][line.start.col];
        if (a == Mark::None) {
            continue;
        }
        const Mark b = grid_[line.middle.row][line.middle.col];
        const Mark c = grid_[line.end.row][line.end.col];
        if (a == b && b == c) {
            return line;
        }
    }
    return std::nullopt;
}

Mark Board::checkWinner() const noexcept {
    const auto line = winningLine();
    if (!line.has_value()) {
        return Mark::None;
    }
    return grid_[line->start.row][line->start.col];
}

GameStatus Board::status() const noexcept {
    const Mark winner = checkWinner();
    if (winner == Mark::X) {
        return GameStatus::XWon;
    }
    if (winner == Mark::O) {
        return GameStatus::OWon;
    }
    if (isFull()) {
        return GameStatus::Draw;
    }
    return GameStatus::InProgress;
}

}  // namespace tictactoe
