# Minimax Algorithm Explanation

The **Hard** computer difficulty (`MinimaxStrategy`) implements the **Minimax** adversarial search algorithm with **depth-adjusted scoring** and **alpha-beta pruning**.

## 1. Game Tree & Zero-Sum Evaluation

Tic-Tac-Toe is a deterministic, two-player, zero-sum game with perfect information. From any board state, `MinimaxStrategy` explores all legal future moves recursively up to terminal states (win, loss, or draw):

- **AI wins** at search `depth`: score = `10 - depth`
  - Subtracting `depth` ensures the AI prefers **faster wins** (e.g., winning in 1 move scores `+10` vs `+8` in 3 moves) rather than delaying victory.
- **Opponent wins** at search `depth`: score = `depth - 10`
  - Adding `depth` ensures that if a loss were forced from a contrived starting board, the AI chooses the **longest possible defense**.
- **Draw** (board full with no winner): score = `0`.

## 2. Maximizing vs. Minimizing Layers

- **Maximizing player (AI)**: Picks the move that produces the **maximum** Minimax value, assuming the opponent will reply optimally.
- **Minimizing player (Human/Opponent)**: Picks the move that produces the **minimum** Minimax value.

At the root call (`MinimaxStrategy::selectMove`), the AI evaluates every currently empty cell, simulates placing `aiMark` on a copy of `Board` (preserving `Board`'s encapsulation), and picks the coordinate with the highest returned score.

## 3. Alpha-Beta Pruning

To reduce the number of explored game states without changing the optimal result, the search tracks:
- `alpha`: the best (highest) guaranteed score found so far along the path for the maximizing player.
- `beta`: the best (lowest) guaranteed score found so far along the path for the minimizing player.

Whenever `beta <= alpha`, the remaining sibling branches cannot influence the final decision and are pruned immediately.

## 4. Complexity & Optimality

- Tic-Tac-Toe has at most `9! = 362,880` terminal leaf states; with alpha-beta pruning, `MinimaxStrategy` evaluates a move in well under a millisecond even from an empty board.
- Because the full game tree is searched without heuristic cutoffs, `MinimaxStrategy` is **mathematically unbeatable**: it will always win if the opponent makes any mistake and will at worst force a draw against optimal play. This property is verified exhaustively in `tests/test_tictactoe.cpp` (`testMinimaxUnbeatable`).
