#pragma once

#include "tictactoe/Board.hpp"
#include "tictactoe/Player.hpp"
#include "tictactoe/ScoreBoard.hpp"
#include "tictactoe/Strategy.hpp"
#include "tictactoe/Types.hpp"

#include <memory>

namespace tictactoe {

/// @brief Identifies which player slot moves first in a round.
enum class FirstMover {
    Player1,  // "You" in PvC, or Player 1 in PvP
    Player2   // "Computer" in PvC, or Player 2 in PvP
};

/**
 * @brief Coordinates a Tic-Tac-Toe match: manages Board, polymorphic Players,
 *        turn alternation, move validation, and ScoreBoard tracking.
 */
class Game {
public:
    Game();

    /**
     * @brief Applies new match configuration, resets scores if mode changes, and starts a new round.
     */
    void configure(GameMode mode,
                   Difficulty difficulty,
                   Mark player1Mark,
                   FirstMover firstMover);

    /**
     * @brief Updates computer difficulty without resetting the current board or scores.
     *        Demonstrates runtime Strategy swapping on ComputerPlayer.
     */
    void setDifficulty(Difficulty difficulty);

    /// @brief Clears the board for a new round while preserving the scoreboard.
    void startNewRound();

    /// @brief Resets the scoreboard to zero and starts a fresh round.
    void resetScores();

    /**
     * @brief Supplies a human move at @p pos and advances the turn polymorphically.
     * @return true if the move was accepted and applied; false if invalid/not human turn.
     */
    bool submitHumanMove(Position pos);

    /**
     * @brief Executes the current player's turn polymorphically through Player::chooseMove.
     * @return true if a move was placed on the board; false if waiting for human input
     *         or if the round is already over.
     * @throws InvalidMoveException if a player selects an illegal coordinate.
     */
    bool advanceTurn();

    bool isCurrentPlayerHuman() const noexcept;
    const Player& currentPlayer() const;
    const Player& player1() const;
    const Player& player2() const;
    const Board& board() const noexcept;
    const ScoreBoard& scores() const noexcept;

    GameMode mode() const noexcept;
    Difficulty difficulty() const noexcept;
    Mark player1Mark() const noexcept;
    FirstMover firstMover() const noexcept;
    GameStatus status() const noexcept;

    /// @brief Factory helper creating the concrete Strategy for a given Difficulty.
    static std::unique_ptr<Strategy> createStrategy(Difficulty difficulty);

private:
    void rebuildPlayers();
    void switchTurn() noexcept;
    void recordScoreIfFinished() noexcept;

    Board board_;
    GameMode mode_{GameMode::PlayerVsComputer};
    Difficulty difficulty_{Difficulty::Hard};
    Mark player1Mark_{Mark::X};
    FirstMover firstMover_{FirstMover::Player1};

    std::unique_ptr<Player> player1_;
    std::unique_ptr<Player> player2_;
    Player* currentPlayer_{nullptr};

    ScoreBoard scores_;
    bool roundScored_{false};
};

}  // namespace tictactoe
