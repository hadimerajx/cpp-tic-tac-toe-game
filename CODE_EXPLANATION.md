# Code Explanation

## 1. Project files
| File | Job |
|---|---|
| `src/main.cpp` | Menu, turns, rounds, restart |
| `src/game.cpp` | Board, moves, winner and draw checks |
| `src/ai.cpp` | Computer player |
| `src/score.cpp` | Scoreboard and file handling |
| `src/input.cpp` | Safe number input |
| `include/*.h` | Declarations shared between the `.cpp` files |
| `tests/test_game.cpp` | Automatic tests (not part of the game) |

A **header** (`.h`) says *what* exists. A **source file** (`.cpp`) says *how* it works.
The lines `#ifndef`, `#define`, `#endif` are an *include guard*: they stop a header being read twice.

## 2. Header files used
| Header | Why it is included |
|---|---|
| `<iostream>` | `std::cout` and `std::cin` for screen and keyboard |
| `<string>` | `std::string` and `std::getline` |
| `<sstream>` | `std::istringstream`, to read a number out of a line of text |
| `<fstream>` | `std::ifstream` / `std::ofstream` to read and write files |
| `<cstdlib>` | `std::rand`, `std::srand`, `std::exit` |
| `<ctime>` | `std::time`, used to seed the random numbers |
| `<cstdio>` | Tests only: create and delete a temporary file |
| `"game.h"`, `"ai.h"`, `"score.h"`, `"input.h"` | Our own declarations |

## 3. Important constants and variables
| Name | Meaning |
|---|---|
| `SIZE` | Board width and height (3) |
| `EMPTY` | A space, meaning "no symbol here" (also means "no winner") |
| `SCORE_FILE` | `"scores.txt"` |
| `board.cells[3][3]` | The nine cells |
| `turn` | Whose turn it is: `'X'` or `'O'` |
| `firstTurn` | Who starts each round |
| `vsComputer` | `true` in Player vs Computer mode |
| `hard` | `true` for the smart computer |
| `move` | Cell number chosen (1-9, 0 = quit) |
| `winner` | `'X'`, `'O'` or `EMPTY` |
| `scores` | One `Scoreboard` structure holding all six counters |
| `choice` | Main menu selection |
| `depth` | How many moves ahead the AI is looking |
| `best`, `bestScore`, `bestPosition` | The best result the AI has found so far |

## 4. Structures
`struct Board` holds a 2D array. Putting the array in a structure lets us pass or **copy** the whole board easily.

`struct Scoreboard` groups six related counters, so we pass one variable instead of six.

## 5. How the 3x3 board works
```
position:      row, col:
 1 | 2 | 3     0,0 | 0,1 | 0,2
 4 | 5 | 6     1,0 | 1,1 | 1,2
 7 | 8 | 9     2,0 | 2,1 | 2,2
```
The player types one number. We convert it:
```cpp
int row = (position - 1) / SIZE;   // whole-number division
int col = (position - 1) % SIZE;   // remainder
```
Example: position 6 gives row `5 / 3 = 1`, col `5 % 3 = 2`.

## 6. Functions in game.cpp

### initBoard
- **Purpose:** empty the board before a round.
- **Logic:** two nested loops set all nine cells to `EMPTY`.
- **Parameters:** `Board& board` (a reference, so the real board changes). **Returns:** nothing.
- **Example:** `initBoard(board);`

### displayBoard
- **Purpose:** print the board.
- **Logic:** loops over rows and columns. For an empty cell, `'1' + row * SIZE + col` produces the character of its position number; `static_cast<char>` turns the result back into a `char`. `|` and `---` draw the grid lines.
- **Parameters:** `const Board&` (read only). **Returns:** nothing.
- **Example:** on a new board it shows the numbers 1 to 9.

### makeMove
- **Purpose:** place a symbol if the move is legal.
- **Logic:** reject numbers outside 1-9, convert to row and column, reject a filled cell, otherwise store the symbol.
- **Parameters:** board, position, symbol. **Returns:** `true` on success, `false` otherwise.
- **Example:** `makeMove(board, 5, 'X')` puts X in the centre. Calling it again for 5 returns `false`.

### checkWinner
- **Purpose:** find three in a line.
- **Logic:** `const char (*c)[SIZE] = board.cells;` makes `c` a **pointer** to a row of three characters, so `c[1][2]` is a short way to write `board.cells[1][2]`. The loop checks row `i` and column `i` (3 + 3 lines). Then both diagonals are checked (2 lines). That is all **8 winning lines**. We test that a cell is not empty first, because three empty cells are also "equal".
- **Parameters:** `const Board&`. **Returns:** `'X'`, `'O'` or `EMPTY`.
- **Example:** X on 1, 5, 9 returns `'X'`.

### isBoardFull
- **Purpose:** help detect a draw.
- **Logic:** return `false` at the first empty cell; if the loops finish, the board is full.
- **Parameters:** `const Board&`. **Returns:** `bool`.
- **Example:** a new board returns `false`.

**Draw rule:** board is full **and** `checkWinner` returns `EMPTY`. A winner is checked first, so a win on the ninth move is not called a draw.

## 7. The computer (ai.cpp)

### getRandomMove (Easy)
- **Purpose:** choose any free cell.
- **Logic:** collect free positions in the array `freeCells`, count them, pick index `std::rand() % count`.
- **Parameters:** `const Board&`. **Returns:** a position, or 0 if the board is full.
- **Example:** if only 2 and 8 are free, it returns 2 or 8.

### minimax (Hard)
- **Purpose:** judge how good a board is when both sides play perfectly.
- **Logic:** it is **recursive** (it calls itself).
  1. Computer has won: return `10 - depth` (sooner is better).
  2. Human has won: return `depth - 10` (later is better).
  3. Board full: return 0.
  4. Otherwise try every free cell, call `minimax` for the other player, then **undo** the move.
  5. On the computer's turn keep the highest score; on the human's turn keep the lowest.

  `computerTurn ? score > best : score < best` means "use `>` for the computer, `<` for the human". `best` starts at -100 or 100 so the first real score replaces it.
- **Parameters:** board, `turn`, `computer`, `human`, `depth`. **Returns:** an `int` score.
- **Example:** if the computer can complete a line right now, that branch scores 9 (when called at depth 1).

### getBestMove
- **Purpose:** choose the computer's cell.
- **Logic:** try each free cell, score it with `minimax`, undo, remember the highest. With equal scores the lowest number is kept.
- **Parameters:** a **copy** of the board, computer symbol, human symbol. **Returns:** position 1-9 (0 if full).
- **Example:** X has 1 and 2, O has 5: it returns 3 to block.

The hard computer cannot be beaten. The best you can do is draw.

## 8. Input (input.cpp)

### parseNumber
- **Purpose:** accept only one whole number.
- **Logic:** `stream >> number` fails for letters or empty text. `stream >> extra` succeeds only if something is left over, so `5abc` and `1.5` are rejected.
- **Parameters:** the text, and `int& number` for the result. **Returns:** `bool`.
- **Example:** `" 5 "` gives `true` and 5.

### readChoice
- **Purpose:** keep asking until the input is valid.
- **Logic:** `while (true)` reads a full line with `getline`, checks it with `parseNumber` and the range, and returns it. If input is closed (Ctrl+D or Ctrl+Z) it exits, to avoid an endless loop.
- **Parameters:** prompt, lowest, highest. **Returns:** the number.
- **Example:** `readChoice("Choice: ", 1, 6)`

## 9. Scoreboard and files (score.cpp)

### resetScores
Sets all six counters to 0. **Parameter:** `Scoreboard&`. **Returns:** nothing. **Example:** `resetScores(scores);`

### recordResult
- **Purpose:** add one win or draw.
- **Logic:** an `int*` pointer named `counter` is aimed at the correct counter with `&` (address of). `(*counter)++` increases the value it points to. It starts as `nullptr` (points to nothing).
- **Parameters:** scores, `vsComputer`, `winner`. **Returns:** nothing.
- **Example:** `recordResult(scores, true, 'O')` adds one to `computerWins`.

### loadScores
- **Purpose:** read saved scores.
- **Logic:** reset to zero, open the file (`fileName.c_str()`), read six numbers into `temp`. Copy `temp` into `scores` only if all are present and not negative.
- **Parameters:** scores, file name. **Returns:** `false` if missing or damaged.
- **Example:** file `2 1 0 0 3 1` means X 2, O 1, computer wins 3.

### saveScores
- **Purpose:** write scores to disk.
- **Logic:** open with `ofstream` (replaces old content), write six numbers, close, check for errors.
- **Parameters:** scores, file name. **Returns:** `true` if saved.
- **Example:** `saveScores(scores, "scores.txt");`

### displayScores
Prints the counters. **Parameter:** `const Scoreboard&`. **Returns:** nothing. **Example:** menu option 3.

`scores.txt` is created in the folder you run the program from.

## 10. main.cpp

### showInstructions
Prints the rules. No parameters, returns nothing. **Example:** menu option 5.

### playRound
- **Purpose:** play one game.
- **Parameters:** scores, `vsComputer`, `hard`, `firstTurn`. **Returns:** `true` if finished, `false` if a player quit.
- **Logic:**
  1. Create and empty the board.
  2. Show it.
  3. Get a move from the computer, or from the player with `readChoice`.
  4. If the cell is taken, `continue` asks the **same** player again.
  5. If there is a winner or the board is full: show result, record, save, return.
  6. Otherwise switch turns: `turn = (turn == 'X') ? 'O' : 'X';`
- **Example:** `playRound(scores, false, true, 'X')` is a two-player game.

### playGame
- **Purpose:** set up a mode and handle restart.
- **Logic:** in computer mode, ask difficulty and who starts. A `while` loop calls `playRound`; choosing Restart runs it again with a fresh board, choosing Main menu uses `break`.
- **Parameters:** scores, `vsComputer`. **Returns:** nothing.
- **Example:** `playGame(scores, true);`

### main
- **Purpose:** program start.
- **Logic:** `std::srand(std::time(nullptr))` seeds randomness so Easy mode differs each run. Load scores, then a `do...while` loop shows the menu and a `switch` runs the choice until 6.
- **Parameters:** none. **Returns:** 0 (success).

## 11. How it all fits together
```
main
 ├─ loadScores ─ resetScores
 └─ menu loop ─ readChoice ─ parseNumber
      ├─ playGame
      │    └─ playRound
      │         ├─ initBoard, displayBoard
      │         ├─ readChoice  or  getBestMove ─ minimax / getRandomMove
      │         ├─ makeMove
      │         ├─ checkWinner, isBoardFull
      │         └─ recordResult, saveScores
      ├─ displayScores
      ├─ resetScores + saveScores
      └─ showInstructions
```

## 12. Program execution flow
1. The program starts and seeds random numbers.
2. Saved scores are loaded (zeros on first run).
3. The menu appears.
4. You pick a mode (and difficulty and starter against the computer).
5. An empty board appears.
6. Players take turns; each move is validated.
7. After each move the program checks for a win, then a draw.
8. The result is recorded and saved, and the scoreboard shown.
9. You restart or return to the menu.
10. Option 6 ends the program.
