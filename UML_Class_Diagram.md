# UML Class Diagram — Project 3: Tic-Tac-Toe (X-O)

This document defines the object-oriented architecture of the Tic-Tac-Toe application prior to implementation, separating the pure C++ game engine from the Qt6 GUI layer.

## Class Diagram

```mermaid
classDiagram
    direction TB

    class Mark {
        <<enumeration>>
        None
        X
        O
    }

    class GameMode {
        <<enumeration>>
        PlayerVsPlayer
        PlayerVsComputer
    }

    class Difficulty {
        <<enumeration>>
        Easy
        Medium
        Hard
    }

    class GameStatus {
        <<enumeration>>
        InProgress
        XWon
        OWon
        Draw
    }

    class FirstMover {
        <<enumeration>>
        Player1
        Player2
    }

    class Position {
        +int row
        +int col
        +bool isValid() const
        +bool operator==(const Position& other) const
    }

    class WinLine {
        +Position start
        +Position middle
        +Position end
    }

    class InvalidMoveException {
        +InvalidMoveException(const std::string& message)
    }

    class Board {
        -std::array~std::array~Mark, 3~, 3~ grid_
        -int moveCount_
        +Board()
        +void reset()
        +bool isValidPosition(Position pos) const
        +bool isEmpty(Position pos) const
        +bool placeMark(Position pos, Mark mark)
        +void placeMarkOrThrow(Position pos, Mark mark)
        +Mark at(Position pos) const
        +std::vector~Position~ availableMoves() const
        +bool isFull() const
        +int moveCount() const
        +Mark checkWinner() const
        +std::optional~WinLine~ winningLine() const
        +GameStatus status() const
    }

    class Strategy {
        <<interface>>
        +~Strategy()
        +Position selectMove(const Board& board, Mark aiMark)* const
        +std::string name()* const
    }

    class RandomStrategy {
        -mutable std::mt19937 rng_
        +RandomStrategy()
        +explicit RandomStrategy(unsigned int seed)
        +Position selectMove(const Board& board, Mark aiMark) const override
        +std::string name() const override
    }

    class MediumStrategy {
        -mutable std::mt19937 rng_
        +MediumStrategy()
        +explicit MediumStrategy(unsigned int seed)
        +Position selectMove(const Board& board, Mark aiMark) const override
        +std::string name() const override
        -std::optional~Position~ findWinningMove(const Board& board, Mark mark)
    }

    class MinimaxStrategy {
        +Position selectMove(const Board& board, Mark aiMark) const override
        +std::string name() const override
        -int minimax(const Board& board, int depth, bool isMaximizing, Mark aiMark, Mark opponent, int alpha, int beta)
    }

    class Player {
        <<abstract>>
        #Mark symbol_
        #std::string name_
        +Player(Mark symbol, std::string name)
        +virtual ~Player()
        +Mark symbol() const
        +const std::string& name() const
        +virtual std::optional~Position~ chooseMove(const Board& board)* const
        +virtual bool isHuman()* const
    }

    class HumanPlayer {
        -mutable std::optional~Position~ pendingMove_
        +HumanPlayer(Mark symbol, std::string name)
        +void setPendingMove(Position pos)
        +void clearPendingMove()
        +std::optional~Position~ chooseMove(const Board& board) const override
        +bool isHuman() const override
    }

    class ComputerPlayer {
        -std::unique_ptr~Strategy~ strategy_
        +ComputerPlayer(Mark symbol, std::string name, std::unique_ptr~Strategy~ strategy)
        +void setStrategy(std::unique_ptr~Strategy~ strategy)
        +std::string strategyName() const
        +std::optional~Position~ chooseMove(const Board& board) const override
        +bool isHuman() const override
    }

    class ScoreBoard {
        -int player1Wins_
        -int player2Wins_
        -int draws_
        +void recordResult(GameStatus status, Mark player1Mark)
        +void reset()
        +int player1Wins() const
        +int player2Wins() const
        +int draws() const
    }

    class Game {
        -Board board_
        -GameMode mode_
        -Difficulty difficulty_
        -Mark player1Mark_
        -FirstMover firstMover_
        -std::unique_ptr~Player~ player1_
        -std::unique_ptr~Player~ player2_
        -Player* currentPlayer_
        -ScoreBoard scores_
        -bool roundScored_
        +Game()
        +void configure(GameMode mode, Difficulty difficulty, Mark player1Mark, FirstMover firstMover)
        +void setDifficulty(Difficulty difficulty)
        +void startNewRound()
        +void resetScores()
        +bool submitHumanMove(Position pos)
        +bool advanceTurn()
        +bool isCurrentPlayerHuman() const
        +const Player& currentPlayer() const
        +const Board& board() const
        +const ScoreBoard& scores() const
        +GameMode mode() const
        +Difficulty difficulty() const
        +Mark player1Mark() const
        +FirstMover firstMover() const
        +GameStatus status() const
        -void rebuildPlayers()
        -void switchTurn()
        -static std::unique_ptr~Strategy~ createStrategy(Difficulty difficulty)
    }

    class BoardWidget {
        <<QWidget>>
        -Board board_
        -Mark activeMark_
        -bool interactive_
        -std::optional~Position~ hoveredCell_
        +BoardWidget(QWidget* parent)
        +void setBoard(const Board& board)
        +void setActiveMark(Mark mark)
        +void setInteractive(bool interactive)
        #void paintEvent(QPaintEvent* event) override
        #void mouseMoveEvent(QMouseEvent* event) override
        #void leaveEvent(QEvent* event) override
        #void mousePressEvent(QMouseEvent* event) override
        +cellClicked(int row, int col) <<signal>>
    }

    class MainWindow {
        <<QMainWindow>>
        -Game game_
        -BoardWidget* boardWidget_
        -QRadioButton* pvpRadio_
        -QRadioButton* pvcRadio_
        -QComboBox* difficultyCombo_
        -QComboBox* symbolCombo_
        -QComboBox* firstMoveCombo_
        -QLabel* statusLabel_
        -QLabel* scoreLabel_
        -QPushButton* newRoundButton_
        -QPushButton* resetScoreButton_
        -QTimer* aiTimer_
        +MainWindow(QWidget* parent)
        -void setupUi()
        -void refreshUi()
        -void scheduleAiMoveIfNeeded()
        -void onCellClicked(int row, int col)
        -void onModeOrConfigChanged()
        -void onDifficultyChanged()
        -void onNewRound()
        -void onResetScore()
    }

    Strategy <|.. RandomStrategy : implements
    Strategy <|.. MediumStrategy : implements
    Strategy <|.. MinimaxStrategy : implements

    Player <|-- HumanPlayer : extends
    Player <|-- ComputerPlayer : extends

    ComputerPlayer o--> Strategy : uses
    Game *-- Board : owns
    Game *-- ScoreBoard : owns
    Game *-- "2" Player : manages
    Board ..> InvalidMoveException : throws
    Board ..> Position : uses
    Board ..> WinLine : returns

    MainWindow *-- Game : owns
    MainWindow *-- BoardWidget : displays
```

## OOP Principles Applied

1. **Abstraction**: `Player` defines the abstract contract `chooseMove(const Board&)` and `Strategy` defines the abstract contract `selectMove(const Board&, Mark)`.
2. **Inheritance**: `HumanPlayer` and `ComputerPlayer` inherit from `Player`. `RandomStrategy`, `MediumStrategy`, and `MinimaxStrategy` inherit from `Strategy`. `InvalidMoveException` inherits from `std::runtime_error`.
3. **Polymorphism**: `Game` stores `std::unique_ptr<Player>` and calls `currentPlayer_->chooseMove(board_)` without branching on player type. `ComputerPlayer` delegates move selection to `std::unique_ptr<Strategy>` via `strategy_->selectMove(...)`.
4. **Encapsulation**: `Board` keeps `grid_` and `moveCount_` private and only permits mutation via validated methods (`placeMark`, `placeMarkOrThrow`, `reset`). `Game` encapsulates turn order, scoring, and round state.
5. **Strategy Pattern**: Computer difficulty (`Easy`, `Medium`, `Hard`) can be swapped dynamically by changing the `Strategy` object on `ComputerPlayer` without modifying `ComputerPlayer` or `Game`.
6. **Separation of Concerns**: All core game logic (`Board`, `Player`, `Strategy`, `Game`, `ScoreBoard`) lives in pure standard C++17 with zero Qt dependencies, enabling standalone unit testing.
