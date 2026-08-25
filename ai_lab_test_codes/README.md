# AI Lab Test — C++ Solutions

Covers: Problem Solving using AI, Intelligent Agents, and Uninformed Search.

## From your labs

| File | Topic |
|---|---|
| `1_tic_tac_toe.cpp` | Tic-Tac-Toe from an input matrix (traditional programming). Includes time-complexity analysis in comments. |
| `2_water_jug.cpp` | Water Jug problem (4L/3L → get 2L) solved via BFS state-space search. |
| `3_smart_parking_bfs.cpp` | Smart Parking System — nearest available space via BFS. |
| `4_cleaning_robot_reflex_agents.cpp` | Smart Cleaning Robot — Simple Reflex Agent vs Model-Based Reflex Agent. |
| `5_delivery_robot_goal_utility_agents.cpp` | Delivery Robot — Goal-Based Agent (BFS) vs Utility-Based Agent (weighted cost function). |
| `6_ucs_delivery_robot.cpp` | Cost-Aware Delivery Robot using Uniform Cost Search. |
| `7_dls_rescue_robot.cpp` | Rescue Robot using Depth-Limited Search (two runs, L=18 and L=25). |

## Bonus — other classic questions likely on the test

| File | Topic |
|---|---|
| `8_bonus_8puzzle_bfs.cpp` | 8-Puzzle solved with BFS. |
| `9_bonus_n_queens.cpp` | N-Queens via backtracking (DFS with pruning). |
| `10_bonus_missionaries_cannibals.cpp` | Missionaries and Cannibals via BFS. |
| `11_bonus_vacuum_cleaner_agent.cpp` | Classic 2-room Vacuum World simple reflex agent (Russell & Norvig intro example). |
| `12_bonus_dfs_maze.cpp` | Maze solved with plain DFS — good for contrasting with BFS/UCS/DLS. |
| `13_bonus_iterative_deepening_search.cpp` | Iterative Deepening Search — the natural follow-up to DLS (repeats DLS with increasing depth limits). |
| `14_bonus_bidirectional_search.cpp` | Bidirectional Search — simultaneous BFS from start and goal, meets in the middle. |
| `15_bonus_romania_map_bfs_dfs_ucs.cpp` | The classic AIMA "Arad to Bucharest" road-map problem — BFS vs DFS vs UCS on the same graph. |
| `16_bonus_graph_coloring.cpp` | Graph Coloring (CSP) via backtracking — often paired with N-Queens. |

## How to compile & run

```bash
g++ -std=c++17 -O2 1_tic_tac_toe.cpp -o tic_tac_toe
./tic_tac_toe
```

Do the same for every file (swap the filename). Files that read from `cin`
(`1_tic_tac_toe.cpp`, `9_bonus_n_queens.cpp`) will prompt you for input;
everything else runs directly on a built-in ≥10×10 example grid, matching
the format from your lab sheets.

## Notes while revising

- **BFS** (`3`, part of `5`, `8`, `10`, `14`, `15`) → shortest path when all step costs are equal.
- **UCS** (`6`, `15`) → shortest *cost* path when step costs differ; always expands the frontier node with the lowest `g(n)` via a min-heap.
- **DLS** (`7`) → DFS with a depth cutoff `L`; guaranteed to terminate but can miss a solution deeper than `L`, and isn't guaranteed optimal.
- **IDS** (`13`) → DLS repeated with increasing `L`; gets BFS's optimality with DFS's low memory.
- **Bidirectional Search** (`14`) → search from both ends at once, roughly halves the effective search depth.
- **Backtracking / CSP** (`9`, `16`) → DFS over partial assignments with pruning as soon as a constraint is violated.
- **Simple Reflex Agent** (`4`, `11`) → acts only on the current percept, no memory, can revisit/cycle.
- **Model-Based Reflex Agent** (`4`) → keeps an internal model (visited/cleaned cells) and *plans* toward unexplored/dirty cells, so it is far more efficient (fewer movements, fewer repeated visits).
- **Goal-Based Agent** (`5`) → only cares about reaching the goal via *some* path (BFS shortest).
- **Utility-Based Agent** (`5`) → picks the path that optimizes a weighted cost function, even if it's longer in raw movement count.

Good luck with the test!
