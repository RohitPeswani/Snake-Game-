# Code Smell Audit — Baseline (Commit fbea4bb)

## Confirmed Findings

### 1. Inappropriate Intimacy / Feature Envy
- **Severity**: HIGH
- **Confidence**: C4
- **Evidence**: [snake.cpp:27-28](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L27-L28), [snake.cpp:77](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L77), [snake.cpp:113](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L113), [snake.cpp:151-158](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L151-L158), [snake.cpp:188-189](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L188-L189)
- **Explanation**: The `Game` class directly accesses and manipulates the internal fields of the `Snake` class (`snake.body` and `snake.dir`) instead of communicating via clean interfaces or getters/setters. For example, `Game::logic` directly calls `snake.body.pop_back()` to shrink the snake, and `Game::input` directly overrides `snake.dir`.

### 2. Divergent Change
- **Severity**: HIGH
- **Confidence**: C3
- **Evidence**: [snake.cpp:58](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L58)
- **Explanation**: The `Game` class violates the Single Responsibility Principle. It serves as the coordinator of rendering (Windows console manipulation), input listening (`_kbhit()` and `_getch()`), game execution flow, and physics/rules logic (collisions, scoring). Any change to the graphics engine, input layout, or physics engine requires modifying this same class.

### 3. Primitive Obsession
- **Severity**: MEDIUM
- **Confidence**: C4
- **Evidence**: [snake.cpp:12-15](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L12-L15), [snake.cpp:28](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L28)
- **Explanation**: 
  - Global mutable primitive variables (`score`, `applesEaten`, `bombsHit`, `gameOver`) are used to manage state, preventing the creation of parallel game instances or clean state isolation.
  - The direction is represented using a raw `char` (`dir = 'R'`) and hardcoded character literals (`'U'`, `'D'`, `'L'`, `'R'`) rather than an enum class.

### 4. Long Method
- **Severity**: HIGH
- **Confidence**: C4
- **Evidence**: [snake.cpp:95](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L95), [snake.cpp:162](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L162)
- **Explanation**:
  - `Game::draw` (48 lines) performs cursor manipulation, score printing, and nested loop drawing of all entities (walls, head, body, fruit, rocks, bombs).
  - `Game::logic` (43 lines) coordinates movement, checks for game over conditions, handles rock collisions, processes bomb hits (shrinking and scoring), and manages fruit consumption. Both exceed 20 lines and perform multiple duties.

### 5. Duplicate Code
- **Severity**: HIGH
- **Confidence**: C3
- **Evidence**: [snake.cpp:55](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L55), [snake.cpp:108](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L108)
- **Explanation**: The board boundary coordinates check is duplicated. `Snake::hitWall` duplicates the exact same mathematical boundary conditions that `Game::draw` uses to draw the `WALL` blocks.

---

## Rejected/Suspected Findings

### 1. Temporary Field
- **Severity**: MEDIUM
- **Confidence**: C2
- **Evidence**: [snake.cpp:64](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L64)
- **Explanation**: The string variables `HEAD`, `BODY`, `FRUIT`, etc. are defined as non-static public members of the `Game` class. However, they act as constant visual configurations rather than variables set only under specific conditions. Thus, this is not a true temporary field smell.

### 2. Lazy Class
- **Severity**: LOW
- **Confidence**: C1
- **Evidence**: [snake.cpp:24](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L24)
- **Explanation**: The `Snake` class is quite small (approx. 30 lines). However, it represents a core entity in the game domain with behaviors (movement, growth, self-collision), justifying its existence. It is not a lazy class.
