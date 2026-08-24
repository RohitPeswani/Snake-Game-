# Code Smell Audit — After Lab 1 (Commit e498794)

## Confirmed Findings

### 1. Duplicate Code
- **Severity**: HIGH
- **Confidence**: C4
- **Evidence**:
  - P1/P2 Bomb collision: [snake.cpp:221-235](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L221-L235) vs [snake.cpp:237-251](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L237-L251)
  - P1/P2 Fruit collision: [snake.cpp:253-262](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L253-L262) vs [snake.cpp:264-273](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L264-L273)
  - P1/P2 Death check logic: [snake.cpp:198](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L198) vs [snake.cpp:199](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L199)
  - Boundary coordinate checks: [snake.cpp:59](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L59) vs [snake.cpp:124](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L124)
- **Explanation**: The introduction of the second player resulted in extensive copy-pasting of logic. The bomb collision, fruit collision, and death check logic are duplicated for `snake` and `snake2` with minor variable changes. The boundary checks also remain duplicated between `Snake::hitWall` and `Game::draw`.

### 2. Inappropriate Intimacy / Feature Envy
- **Severity**: HIGH
- **Confidence**: C4
- **Evidence**:
  - Game constructor: [snake.cpp:77-83](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L77-L83)
  - Snake state checks: [snake.cpp:90-96](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L90-L96), [snake.cpp:134-135](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L134-L135)
  - Input mutation: [snake.cpp:170-186](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L170-L186)
  - Logic mutations: [snake.cpp:230-231](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L230-L231), [snake.cpp:246-247](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L246-L247)
- **Explanation**: The intimacy has worsened in this commit. The `Game` class now directly accesses and mutates the internal structure (`body` and `dir`) of *two* separate `Snake` instances (`snake` and `snake2`). The initialization, movement direction updates, and tail-shrinking logic are all performed by the `Game` class directly manipulating the public member variables of `Snake`.

### 3. Long Method
- **Severity**: HIGH
- **Confidence**: C4
- **Evidence**: [snake.cpp:111](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L111), [snake.cpp:191](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L191)
- **Explanation**: 
  - `Game::draw` (49 lines) has grown slightly to handle rendering of both player scores and head/body elements.
  - `Game::logic` (now 84 lines) has doubled in size to handle two-player movement, complex multi-collision resolutions (head-to-body, head-to-rock), and duplicate scoring/item consumption loops. Both methods perform too many distinct operations.

### 4. Divergent Change
- **Severity**: HIGH
- **Confidence**: C3
- **Evidence**: [snake.cpp:62](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L62)
- **Explanation**: The `Game` class is still a single monolithic container for console rendering, keyboard input checking, physics rules, and win/loss scoring state. Adding the second player introduces new reasons for the class to change, such as modifying keybindings (which currently control both snakes simultaneously) or adding support for more players.

### 5. Primitive Obsession
- **Severity**: MEDIUM
- **Confidence**: C4
- **Evidence**: [snake.cpp:12-19](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L12-L19), [snake.cpp:32](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L32)
- **Explanation**:
  - State tracking has expanded with more global mutable variables: `score2`, `applesEaten2`, `bombsHit2`, and `loser`.
  - Direction representation remains a raw `char` checking hardcoded character constants, rather than using a type-safe enum class.

---

## Rejected/Suspected Findings

### 1. Temporary Field
- **Severity**: MEDIUM
- **Confidence**: C2
- **Evidence**: [snake.cpp:69](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L69)
- **Explanation**: The fields `HEAD`, `BODY`, `FRUIT`, etc. are defined as non-static public members of the `Game` class. They serve as constants for visual display configuration, and are not fields set only under specific temporary circumstances. Thus, this is not a true temporary field smell.

### 2. Lazy Class
- **Severity**: LOW
- **Confidence**: C1
- **Evidence**: [snake.cpp:28](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L28)
- **Explanation**: Despite `Snake` being a small class, it acts as a critical entity representing the snake's state and movement in the game. It is not a lazy class.

### 3. Long Parameter List
- **Severity**: MEDIUM
- **Confidence**: C1
- **Evidence**: None
- **Explanation**: No methods contain 4 or more parameters. Therefore, this smell is rejected.
