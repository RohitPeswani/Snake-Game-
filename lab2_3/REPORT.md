# Lab 2_3 — Group A__

---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | Antigravity |
| `ubiquitous-language` install route | Project `.agents/skills/ubiquitous-language/` |
| `refactoring/` pack install route | `.agents/skills/` — copied the course-provided `refactoring/` pack |


---

## 2. What I changed in the glossary — [4]

I removed “Apples Eaten” and “Bombs Hit” because they are gameplay statistics rather than core domain terms.<br>
I corrected the definitions of Head, Body, and Bomb to accurately reflect the behaviour implemented in `snake.cpp`.<br>
I retained and clarified the genuine “Fruit vs. Apple” and “Body vs. Head” ambiguities because the code uses terminology inconsistently.<br>
I also kept the code-drift findings where domain concepts such as Board and Shrink have no direct named representation.

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (the code as you received it) and `lab2_3/audits/lab1-head.md`
(after your Lab-1 PR).

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 0 | — |
| Smells my Lab-1 PR **left untouched** | 5 | `snake.cpp:221-235` (Duplicate Code) |
| Smells my Lab-1 PR **removed** | 0 | — |


---

## 4. Rejected candidates — [6]

| smell reported | `file:line` | why it does not hold |
|---|---|---|
| Temporary Field | `snake.cpp:64` | The `HEAD`, `BODY`, `FRUIT`, and other display characters act as stable visual configuration rather than temporary state used only under specific conditions, so they do not constitute a Temporary Field smell. |
| Lazy Class | `snake.cpp:24` | The `Snake` class represents a core game entity and contains meaningful state and behaviour such as movement, growth, and collision handling, so its small size does not make it a Lazy Class. |
| Temporary Field | `snake.cpp:69` | The display-character fields remain stable configuration values used by the game renderer rather than temporary fields whose usefulness is limited to a particular lifecycle or operation. |

---

## 5. Commit map — [7]


| # | sha | subject | what it is |
  |---|---|---|---|
  | 1 | 7ab8ee5 | docs: add ubiquitous language | glossary |
  | 2 | 519dcf3 | docs: add code smell audit | smell report |
  | 3 | 6420bce | refactor: centralize snake count | the refactor alone |
  | 4 | 8f135ec | feat: add second player | the feature alone |


---

## 6. Two-run measurement — [4]


| | Run 1 (Lab 1) | Run 2 (commit 4) |
|---|---|---|
| Smells introduced | 0 | 0 |
| Lines changed, `git diff --shortstat -w` | 3 files, 172 insertions, 25 deletions | 1 file, 89 insertions, 21 deletions |
| Lines changed, **raw** (no `-w`) | 3 files, 172 insertions, 25 deletions | 1 file, 90 insertions, 22 deletions |
| Functions reached | 6 | 5 |
| Prompts to working code | 1 | 1 |
| Wall-clock time | 2.5 hours | 4 hours |

Commit 3 (the refactor) on its own: **39 insertions, 7 deletions** `-w`, **82 insertions, 50 deletions** raw.



---

## 7. Analysis Q1–Q2 — [5]

**Q1. Which smell did commit 3 actually fix?** Name it from your section 3 report. What was
expensive before, what does it cost now.

Commit 3 addressed Primitive Obsession, specifically the implicit representation of how many snakes the game supports. Before the refactor, the number of snakes was not represented in one explicit place, so supporting another snake required changing multiple parts of the code. Commit 3 introduced NUM_SNAKES as a single source of truth. Now, changing the configured number of snakes requires changing that one constant, although the rest of the implementation is still not designed for an arbitrary number of snakes.

---

**Q2. Compare commit 4 to your Lab-1 diff.** Same feature, same codebase. What changed in
the cost and what did not? If it got worse, say so and explain — that marks the same.


Commit 4 was significantly smaller than the equivalent Lab-1 change. Lab 1 changed 172 lines across 3 files, while Run 2 commit 4 changed 89 lines with whitespace ignored and 90 lines using the raw diff. The main improvement was that commit 3 established a single place for the snake count, allowing the second-player feature to build on the existing structure with less duplication. However, the same underlying design issues remain, including Inappropriate Intimacy, Long Method, Divergent Change, and Duplicate Code. Therefore, the design-first approach reduced the cost of adding the feature, but it did not eliminate all existing design problems.

---

## 8. Analysis Q3–Q4 — [5]

**Q3. Go back through your Lab-1 `LLM-LOG.md`. Did the assistant ever suggest restructuring
before adding the feature?** Quote it if it did. If it did not, what would have had to be
different in your prompt?

No. The Lab-1 assistant did not suggest a separate restructuring step before implementing the second player. It focused directly on adding the requested feature. For it to suggest restructuring, the prompt would have needed to explicitly ask the assistant to first inspect the existing design, identify structural problems that would make the feature expensive or repetitive, and propose a refactoring before implementing the feature.

---

**Q4. How do you know commit 3 did not change behaviour?** Answer honestly. Most of you will
find that you do not know. Say that plainly if it is true, and describe what you would have
needed in order to actually know.

I do not know with complete confidence that commit 3 preserved all behaviour. I compiled the program and manually checked that it still ran correctly, but that is not sufficient to prove behavioural equivalence. To establish this properly, I would need regression tests covering existing behaviour such as movement, wall and self-collision, fruit consumption, bomb interactions, scoring, and game-over conditions. Running the same tests before and after commit 3 and comparing the results would provide much stronger evidence that the refactor did not change behaviour.

---


