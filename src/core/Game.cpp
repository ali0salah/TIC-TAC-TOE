#include "tictactoe/Game.hpp"

#include "tictactoe/ComputerPlayer.hpp"
#include "tictactoe/HumanPlayer.hpp"
#include "tictactoe/MediumStrategy.hpp"
#include "tictactoe/MinimaxStrategy.hpp"
#include "tictactoe/RandomStrategy.hpp"

#include <stdexcept>

namespace tictactoe {

Game::Game() {
    rebuildPlayers();
    startNewRound();
}

void Game::configure(GameMode mode,
                     Difficulty difficulty,
                     Mark player1Mark,
                     FirstMover firstMover) {
    if (player1Mark == Mark::None) {
        throw std::invalid_argument("Player 1 mark must be X or O.");
    }
    const bool modeChanged = (mode_ != mode);
    mode_ = mode;
    difficulty_ = difficulty;
    player1Mark_ = player1Mark;
    firstMover_ = firstMover;

    if (modeChanged) {
        scores_.reset();
    }
    rebuildPlayers();
    startNewRound();
}

void Game::setDifficulty(Difficulty difficulty) {
    difficulty_ = difficulty;
    if (auto* ai = dynamic_cast<ComputerPlayer*>(player2_.get())) {
        ai->setStrategy(createStrategy(difficulty_));
    }
}

void Game::startNewRound() {
    board_.reset();
    roundScored_ = false;
    if (auto* h1 = dynamic_cast<HumanPlayer*>(player1_.get())) {
        h1->clearPendingMove();
    }
    if (auto* h2 = dynamic_cast<HumanPlayer*>(player2_.get())) {
        h2->clearPendingMove();
    }
    currentPlayer_ = (firstMover_ == FirstMover::Player1) ? player1_.get() : player2_.get();
}

void Game::resetScores() {
    scores_.reset();
    startNewRound();
}

bool Game::submitHumanMove(Position pos) {
    if (board_.status() != GameStatus::InProgress) {
        return false;
    }
    auto* human = dynamic_cast<HumanPlayer*>(currentPlayer_);
    if (!human) {
        return false;
    }
    if (!board_.isEmpty(pos)) {
        return false;
    }
    human->setPendingMove(pos);
    return advanceTurn();
}

bool Game::advanceTurn() {
    if (board_.status() != GameStatus::InProgress || currentPlayer_ == nullptr) {
        return false;
    }

    // Polymorphic dispatch: Game treats HumanPlayer and ComputerPlayer identically via Player.
    const std::optional<Position> move = currentPlayer_->chooseMove(board_);
    if (!move.has_value()) {
        return false;
    }

    board_.placeMarkOrThrow(*move, currentPlayer_->symbol());
    recordScoreIfFinished();

    if (board_.status() == GameStatus::InProgress) {
        switchTurn();
    }
    return true;
}

bool Game::isCurrentPlayerHuman() const noexcept {
    return currentPlayer_ != nullptr && currentPlayer_->isHuman();
}

const Player& Game::currentPlayer() const {
    if (!currentPlayer_) {
        throw GameStateException("No active player.");
    }
    return *currentPlayer_;
}

const Player& Game::player1() const {
    return *player1_;
}

const Player& Game::player2() const {
    return *player2_;
}

const Board& Game::board() const noexcept {
    return board_;
}

const ScoreBoard& Game::scores() const noexcept {
    return scores_;
}

GameMode Game::mode() const noexcept {
    return mode_;
}

Difficulty Game::difficulty() const noexcept {
    return difficulty_;
}

Mark Game::player1Mark() const noexcept {
    return player1Mark_;
}

FirstMover Game::firstMover() const noexcept {
    return firstMover_;
}

GameStatus Game::status() const noexcept {
    return board_.status();
}

std::unique_ptr<Strategy> Game::createStrategy(Difficulty difficulty) {
    switch (difficulty) {
        case Difficulty::Easy:
            return std::make_unique<RandomStrategy>();
        case Difficulty::Medium:
            return std::make_unique<MediumStrategy>();
        case Difficulty::Hard:
        default:
            return std::make_unique<MinimaxStrategy>();
    }
}

void Game::rebuildPlayers() {
    const Mark p2Mark = opponentMark(player1Mark_);
    if (mode_ == GameMode::PlayerVsPlayer) {
        player1_ = std::make_unique<HumanPlayer>(player1Mark_, "Player 1");
        player2_ = std::make_unique<HumanPlayer>(p2Mark, "Player 2");
    } else {
        player1_ = std::make_unique<HumanPlayer>(player1Mark_, "You");
        player2_ = std::make_unique<ComputerPlayer>(p2Mark, "Computer", createStrategy(difficulty_));
    }
}

void Game::switchTurn() noexcept {
    currentPlayer_ = (currentPlayer_ == player1_.get()) ? player2_.get() : player1_.get();
}

void Game::recordScoreIfFinished() noexcept {
    const GameStatus currentStatus = board_.status();
    if (!roundScored_ && currentStatus != GameStatus::InProgress) {
        scores_.recordResult(currentStatus, player1Mark_);
        roundScored_ = true;
    }
}

}  // namespace tictactoe
