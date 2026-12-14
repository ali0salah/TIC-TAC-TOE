#include "tictactoe/Board.hpp"
#include "tictactoe/ComputerPlayer.hpp"
#include "tictactoe/Game.hpp"
#include "tictactoe/HumanPlayer.hpp"
#include "tictactoe/MediumStrategy.hpp"
#include "tictactoe/MinimaxStrategy.hpp"
#include "tictactoe/RandomStrategy.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

using namespace tictactoe;

namespace {

void testAllWinConditions() {
    const std::vector<WinLine> expectedLines = {
        {{0, 0}, {0, 1}, {0, 2}},  // Row 0
        {{1, 0}, {1, 1}, {1, 2}},  // Row 1
        {{2, 0}, {2, 1}, {2, 2}},  // Row 2
        {{0, 0}, {1, 0}, {2, 0}},  // Col 0
        {{0, 1}, {1, 1}, {2, 1}},  // Col 1
        {{0, 2}, {1, 2}, {2, 2}},  // Col 2
        {{0, 0}, {1, 1}, {2, 2}},  // Main diagonal
        {{0, 2}, {1, 1}, {2, 0}},  // Anti-diagonal
    };

    for (Mark winner : {Mark::X, Mark::O}) {
        for (const WinLine& line : expectedLines) {
            Board board;
            assert(board.placeMark(line.start, winner));
            assert(board.status() == GameStatus::InProgress);
            assert(board.placeMark(line.middle, winner));
            assert(board.status() == GameStatus::InProgress);
            assert(board.placeMark(line.end, winner));

            assert(board.checkWinner() == winner);
            assert(board.status() == (winner == Mark::X ? GameStatus::XWon : GameStatus::OWon));

            const auto actualLine = board.winningLine();
            assert(actualLine.has_value());
            assert(actualLine->start == line.start);
            assert(actualLine->middle == line.middle);
            assert(actualLine->end == line.end);
        }
    }
}

void testDrawConditions() {
    // Pattern 1:
    // X O X
    // X O O
    // O X X
    Board b1;
    const std::vector<std::pair<Position, Mark>> moves1 = {
        {{0, 0}, Mark::X}, {{0, 1}, Mark::O}, {{0, 2}, Mark::X},
        {{1, 0}, Mark::X}, {{1, 1}, Mark::O}, {{1, 2}, Mark::O},
        {{2, 0}, Mark::O}, {{2, 1}, Mark::X}, {{2, 2}, Mark::X},
    };
    for (const auto& [pos, mark] : moves1) {
        assert(b1.placeMark(pos, mark));
    }
    assert(b1.isFull());
    assert(b1.checkWinner() == Mark::None);
    assert(!b1.winningLine().has_value());
    assert(b1.status() == GameStatus::Draw);

    // Pattern 2:
    // O X O
    // O X X
    // X O X
    Board b2;
    const std::vector<std::pair<Position, Mark>> moves2 = {
        {{0, 0}, Mark::O}, {{0, 1}, Mark::X}, {{0, 2}, Mark::O},
        {{1, 0}, Mark::O}, {{1, 1}, Mark::X}, {{1, 2}, Mark::X},
        {{2, 0}, Mark::X}, {{2, 1}, Mark::O}, {{2, 2}, Mark::X},
    };
    for (const auto& [pos, mark] : moves2) {
        assert(b2.placeMark(pos, mark));
    }
    assert(b2.status() == GameStatus::Draw);
}

void testInvalidMovesAndExceptions() {
    Board board;
    assert(board.placeMark({0, 0}, Mark::X));

    // Occupied cell returns false in placeMark and throws in placeMarkOrThrow
    assert(!board.placeMark({0, 0}, Mark::O));
    bool threwOccupied = false;
    try {
        board.placeMarkOrThrow({0, 0}, Mark::O);
    } catch (const InvalidMoveException&) {
        threwOccupied = true;
    }
    assert(threwOccupied);

    // Out-of-bounds throws InvalidMoveException
    bool threwBounds = false;
    try {
        board.placeMarkOrThrow({3, 0}, Mark::O);
    } catch (const InvalidMoveException&) {
        threwBounds = true;
    }
    assert(threwBounds);

    // Placing Mark::None throws InvalidMoveException
    bool threwNone = false;
    try {
        board.placeMarkOrThrow({0, 1}, Mark::None);
    } catch (const InvalidMoveException&) {
        threwNone = true;
    }
    assert(threwNone);

    // Playing after win throws InvalidMoveException
    assert(board.placeMark({0, 1}, Mark::X));
    assert(board.placeMark({0, 2}, Mark::X));
    assert(board.status() == GameStatus::XWon);

    bool threwAfterEnd = false;
    try {
        board.placeMarkOrThrow({1, 1}, Mark::O);
    } catch (const InvalidMoveException&) {
        threwAfterEnd = true;
    }
    assert(threwAfterEnd);

    // Null strategy or Mark::None player throws std::invalid_argument
    bool threwNullStrat = false;
    try {
        ComputerPlayer cp(Mark::O, "Bot", nullptr);
    } catch (const std::invalid_argument&) {
        threwNullStrat = true;
    }
    assert(threwNullStrat);

    bool threwNonePlayer = false;
    try {
        HumanPlayer hp(Mark::None, "Nobody");
    } catch (const std::invalid_argument&) {
        threwNonePlayer = true;
    }
    assert(threwNonePlayer);
}

void testEasyAndMediumStrategies() {
    Board board;
    board.placeMark({0, 0}, Mark::X);
    board.placeMark({0, 1}, Mark::X);
    board.placeMark({1, 0}, Mark::O);

    RandomStrategy easy(42);
    const Position easyMove = easy.selectMove(board, Mark::O);
    assert(board.isEmpty(easyMove));

    // Medium must block X's immediate win at (0, 2)
    MediumStrategy medium(42);
    const Position blockMove = medium.selectMove(board, Mark::O);
    assert((blockMove == Position{0, 2}));

    // Medium must take its own immediate win at (2, 0) over blocking
    Board winBoard;
    winBoard.placeMark({0, 0}, Mark::O);
    winBoard.placeMark({1, 0}, Mark::O);
    winBoard.placeMark({0, 1}, Mark::X);
    winBoard.placeMark({0, 2}, Mark::X);
    const Position winMove = medium.selectMove(winBoard, Mark::O);
    assert((winMove == Position{2, 0}));
}

void verifyMinimaxNeverLosesRecursive(Board board, bool aiTurn, Mark aiMark, const MinimaxStrategy& ai) {
    const GameStatus st = board.status();
    if (st != GameStatus::InProgress) {
        const GameStatus humanWinStatus = (aiMark == Mark::X) ? GameStatus::OWon : GameStatus::XWon;
        assert(st != humanWinStatus);
        return;
    }

    if (aiTurn) {
        const Position move = ai.selectMove(board, aiMark);
        assert(board.placeMark(move, aiMark));
        verifyMinimaxNeverLosesRecursive(board, false, aiMark, ai);
    } else {
        const Mark humanMark = opponentMark(aiMark);
        for (const Position& move : board.availableMoves()) {
            Board next = board;
            assert(next.placeMark(move, humanMark));
            verifyMinimaxNeverLosesRecursive(next, true, aiMark, ai);
        }
    }
}

void testMinimaxUnbeatable() {
    MinimaxStrategy ai;

    // Immediate win preference
    Board winNow;
    winNow.placeMark({0, 0}, Mark::O);
    winNow.placeMark({1, 1}, Mark::O);
    winNow.placeMark({0, 1}, Mark::X);
    winNow.placeMark({2, 1}, Mark::X);
    assert((ai.selectMove(winNow, Mark::O) == Position{2, 2}));

    // Exhaustive search: AI as X (first mover) never loses
    verifyMinimaxNeverLosesRecursive(Board{}, true, Mark::X, ai);

    // Exhaustive search: AI as O (second mover) never loses against any opening
    verifyMinimaxNeverLosesRecursive(Board{}, false, Mark::O, ai);
}

void testPolymorphicGameAndScoring() {
    Game game;
    // Configure PvP: Player 1 = X, Player 2 = O, Player 1 moves first
    game.configure(GameMode::PlayerVsPlayer, Difficulty::Easy, Mark::X, FirstMover::Player1);
    assert(game.isCurrentPlayerHuman());
    assert(game.currentPlayer().symbol() == Mark::X);

    assert(game.submitHumanMove({0, 0}));  // X
    assert(game.submitHumanMove({1, 0}));  // O
    assert(game.submitHumanMove({0, 1}));  // X
    assert(game.submitHumanMove({1, 1}));  // O
    assert(game.submitHumanMove({0, 2}));  // X wins

    assert(game.status() == GameStatus::XWon);
    assert(game.scores().player1Wins() == 1);
    assert(game.scores().player2Wins() == 0);
    assert(game.scores().draws() == 0);

    // Subsequent moves after win are rejected
    assert(!game.submitHumanMove({2, 2}));

    // Configure PvC: Human = O, Computer = X, Computer moves first
    game.configure(GameMode::PlayerVsComputer, Difficulty::Hard, Mark::O, FirstMover::Player2);
    assert(!game.isCurrentPlayerHuman());
    assert(game.advanceTurn());  // Computer makes opening move as X
    assert(game.board().moveCount() == 1);
    assert(game.isCurrentPlayerHuman());
    assert(game.currentPlayer().symbol() == Mark::O);

    // Swap strategy dynamically via Game::setDifficulty
    game.setDifficulty(Difficulty::Medium);
    assert(game.difficulty() == Difficulty::Medium);

    game.resetScores();
    assert(game.scores().player1Wins() == 0);
    assert(game.scores().player2Wins() == 0);
    assert(game.scores().draws() == 0);
}

}  // namespace

int main() {
    testAllWinConditions();
    testDrawConditions();
    testInvalidMovesAndExceptions();
    testEasyAndMediumStrategies();
    testMinimaxUnbeatable();
    testPolymorphicGameAndScoring();

    std::cout << "All Tic-Tac-Toe tests passed successfully!" << std::endl;
    return 0;
}
