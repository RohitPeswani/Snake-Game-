# Ubiquitous Language

## Game Entities

| Term | Definition | Aliases to avoid | In code |
|---|---|---|---|
| **Snake** | The player-controlled entity consisting of a head and body segments that moves across the board. | Serpent, player | `Snake` — [snake.cpp:24](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L24) |
| **Head** | The leading segment of the snake whose position determines where collisions and interactions occur. | Leader, front | `body[0]` — [snake.cpp:33](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L33) ⚠ |
| **Body** | The segments of the snake that follow the head. | Tail, segments, torso | `body` — [snake.cpp:27](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L27) ⚠ |
| **Apple** | A collectible item that increases the player's score by 10 points and causes the snake to grow. | Fruit, food, target | `fruits` — [snake.cpp:62](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L62) ⚠ |
| **Bomb** | An obstacle that decreases the player's score by 20 points, without allowing the score to become negative, and shrinks the snake by one segment when it has more than one segment. | Mine, hazard | `bombs` — [snake.cpp:62](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L62)  |
| **Rock** | A stationary obstacle that ends the game immediately upon collision. | Stone, block | `rocks` — [snake.cpp:62](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L62) |

## Board & Environment

| Term | Definition | Aliases to avoid | In code |
|---|---|---|---|
| **Board** | The coordinate grid area within which the snake moves and entities are spawned. | Field, grid, play area | *(absent)* ⚠ |
| **Wall** | The outer border of the board which triggers a game over upon collision. | Boundary, edge | `WALL` — [snake.cpp:64](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L64) |


## Game Rules & State

| Term | Definition | Aliases to avoid | In code |
|---|---|---|---|
| **Score** | The total points earned by the player during gameplay. | Points, current score | `score` — [snake.cpp:12](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L12) |
| **Game Over** | The state where gameplay stops due to a collision or user exit. | Dead, ended | `gameOver` — [snake.cpp:15](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L15) |
| **Direction** | The orientation (Up, Down, Left, Right) in which the snake's head moves. | Dir, heading | `dir` — [snake.cpp:28](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L28) |
| **Grow** | The action where the snake's body increases in length by one segment. | Length increase, extend | `grow()` — [snake.cpp:52](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L52) |
| **Shrink** | The action where the snake's body decreases in length by one segment. | Decrease length, contract | *(absent)* ⚠ |

## Relationships

- A **Snake** consists of exactly one **Head** and zero or more **Body** segments.
- The **Board** contains one **Snake**, and multiple **Apples**, **Bombs**, and **Rocks**.
- The **Snake** moves in a specific **Direction** on the **Board**.
- Eating an **Apple** increases the **Score** by 10 and causes the **Snake** to **Grow**.
- Hitting a **Bomb** decreases the **Score** by 20 and causes the **Snake** to **Shrink**.
- Colliding with a **Wall**, a **Rock**, or the **Snake's** own **Body** triggers a **Game Over** state.

## Example dialogue

> **Dev:** "If the **Snake** hits a **Bomb**, does the game end?"
> **Domain expert:** "No, hitting a **Bomb** only decreases the **Score** and causes the **Snake** to **Shrink** by one segment. The game only ends if the **Snake** hits a **Rock**, a **Wall**, or its own **Body**."
> **Dev:** "What happens if the **Snake** has a length of 1 and hits a **Bomb**? Does it shrink to 0 segments and die?"
> **Domain expert:** "No, the minimum length of the **Snake** is 1 segment (just the **Head**). If it's already at length 1, hitting a **Bomb** will still reduce the **Score** but the **Snake** won't shrink any further. It will not cause a **Game Over**."
> **Dev:** "Got it. When a **Snake** eats an **Apple**, does it grow from the front or the back?"
> **Domain expert:** "The **Snake** **Grows** by adding a segment at the back of its **Body** when it eats an **Apple**."

## Flagged ambiguities

- **Fruit vs. Apple**: The game design (and stats) refers to the collectible item as an **Apple** (represented visually by 🍎), while the code uses `fruits` and `FRUIT`. We recommend using **Apple** consistently to avoid confusion with other types of fruit.
- **Body vs. Head**: The `Snake` class represents the entire sequence of segments using a single vector called `body`, where index `0` represents the **Head** and subsequent indices represent the **Body** segments. This makes the variable name `body` ambiguous, as it includes the head. We recommend distinguishing between the **Head** and **Body segments** both in terminology and code.

## Code drift

Places where the code's name for a concept is not the canonical term. Reported, not renamed.

| Canonical term | Called in code | Location | Note |
|---|---|---|---|
| **Apple** | `fruits` / `FRUIT` | [snake.cpp:62](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L62), [snake.cpp:64](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L64) | The codebase uses `fruits`/`FRUIT` internally but refers to it as "Apple" in user-facing statistics (`applesEaten`) and documentation. |
| **Board** | *(absent)* | — | There is no representation of a board layout/class; it is implicitly defined by `WIDTH` and `HEIGHT` constants in [snake.cpp:9-10](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L9-L10). |
| **Head** | `body[0]` | [snake.cpp:33](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L33), [snake.cpp:39](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L39) | The snake's head is accessed directly as the first element of the `body` vector rather than via a clear property or method (e.g. `head()` or `getHead()`). |
| **Shrink** | `pop_back()` | [snake.cpp:189](file:///c:/Users/admin/Desktop/snake_game/Snake-Game-/snake.cpp#L189) | Unlike growing, which is encapsulated in `Snake::grow()`, shrinking the snake is performed by directly manipulating the `body` vector via `body.pop_back()` in the game logic loop. |
