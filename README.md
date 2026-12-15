# Project 3: Tic-Tac-Toe (X-O) Game — C++ OOP & Qt6

A desktop Tic-Tac-Toe (X-O) application implemented in modern **C++17** using Object-Oriented Programming principles and **Qt6 Widgets** for the graphical user interface.

## Features

- **Two Game Modes**:
  - **Player vs Player**: Local two-player match on the same computer.
  - **Player vs Computer**: Play against an AI opponent with interchangeable strategies.
- **Three AI Difficulty Levels (Strategy Pattern)**:
  - **Easy** (`RandomStrategy`): Selects uniformly at random from empty cells.
  - **Medium** (`MediumStrategy`): Takes immediate wins, blocks immediate opponent wins, otherwise prefers center or picks randomly.
  - **Hard** (`MinimaxStrategy`): Unbeatable AI powered by depth-scored Minimax with alpha-beta pruning.
- **Customizable Match Setup**:
  - Choose your symbol (**X** or **O**).
  - Choose who moves first (**You / Player 1** or **Computer / Player 2**).
- **Interactive Qt6 GUI**:
  - Crisp custom-painted 3x3 grid (`BoardWidget`) with distinct colors for **X** (blue) and **O** (red), hover preview, and winning-line highlight + strike-through.
  - Live turn/result status bar, persistent **Scoreboard** across rounds, **New Round**, and **Reset Score** controls.
- **Clean Architecture & Error Handling**:
  - Pure C++17 core engine (`tictactoe_core`) completely decoupled from Qt6 (`tictactoe_gui`).
  - Input validation and custom exceptions (`InvalidMoveException`, `GameStateException`).

## Project Structure

```text
├── CMakeLists.txt
├── README.md
├── docs/
│   ├── UML_Class_Diagram.md      # Mermaid UML class diagram & OOP breakdown
│   └── Minimax_Explanation.md    # Explanation of depth-scored Minimax + alpha-beta
├── include/tictactoe/
│   ├── Types.hpp                 # Enums, Position, WinLine, custom exceptions
│   ├── Board.hpp                 # Encapsulated 3x3 grid & win/draw detection
│   ├── Strategy.hpp              # Abstract AI Strategy interface
│   ├── RandomStrategy.hpp        # Easy difficulty
│   ├── MediumStrategy.hpp        # Medium difficulty
│   ├── MinimaxStrategy.hpp       # Hard difficulty (Minimax)
│   ├── Player.hpp                # Abstract Player base class
│   ├── HumanPlayer.hpp           # Human player implementation
│   ├── ComputerPlayer.hpp        # Computer player using Strategy
│   ├── ScoreBoard.hpp            # Multi-round score tracking
│   ├── Game.hpp                  # Game controller & turn management
│   └── gui/
│       ├── BoardWidget.hpp       # Custom Qt6 3x3 board widget
│       └── MainWindow.hpp        # Main Qt6 application window
├── src/
│   ├── core/                     # Core C++17 game engine sources
│   ├── gui/                      # Qt6 GUI implementation
│   └── main.cpp                  # Application entry point
└── tests/
    └── test_tictactoe.cpp        # Unit tests (wins, draws, exceptions, AI, Game)
```

## Prerequisites

- **C++17 compiler** (GCC / MinGW-w64 UCRT64, Clang, or MSVC)
- **CMake** (>= 3.16) and **Ninja** (or another generator)
- **Qt6** (`Qt6::Widgets`)

### Windows (MSYS2 UCRT64) Setup

If using MSYS2 UCRT64 (`C:\msys64\ucrt64`):

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-qt6-base mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

## Build & Run

From the project root (`d:\uni\OOP\project`), ensure `C:\msys64\ucrt64\bin` is on your `PATH`:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
cmake -S . -B build -G Ninja
cmake --build build
```

### Run Unit Tests

```powershell
ctest --test-dir build --output-on-failure
```

Or run the test executable directly:

```powershell
.\build\tictactoe_tests.exe
```

### Run the GUI Application

```powershell
.\build\tictactoe_gui.exe
```

## Documentation

- [UML Class Diagram](docs/UML_Class_Diagram.md)
- [Minimax Algorithm Explanation](docs/Minimax_Explanation.md)

## OOP Principles Applied

1. **Abstraction**: `Player` defines the abstract contract `chooseMove(const Board&)` and `Strategy` defines the abstract contract `selectMove(const Board&, Mark)`.
2. **Inheritance**: `HumanPlayer` and `ComputerPlayer` inherit from `Player`. `RandomStrategy`, `MediumStrategy`, and `MinimaxStrategy` inherit from `Strategy`. `InvalidMoveException` and `GameStateException` inherit from `std::runtime_error`.
3. **Polymorphism**: `Game` stores `std::unique_ptr<Player>` and calls `currentPlayer_->chooseMove(board_)` without branching on player type. `ComputerPlayer` delegates move selection to `std::unique_ptr<Strategy>` via `strategy_->selectMove(...)`.
4. **Encapsulation**: `Board` keeps `grid_` and `moveCount_` private and only permits mutation via validated methods (`placeMark`, `placeMarkOrThrow`, `reset`). `Game` encapsulates turn order, scoring, and round state.
5. **Strategy Pattern**: Computer difficulty (`Easy`, `Medium`, `Hard`) can be swapped dynamically by changing the `Strategy` object on `ComputerPlayer` without modifying `ComputerPlayer` or `Game`.
6. **Separation of Concerns**: All core game logic (`Board`, `Player`, `Strategy`, `Game`, `ScoreBoard`) lives in pure standard C++17 with zero Qt dependencies, enabling standalone unit testing.
