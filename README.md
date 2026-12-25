<div align="center">

# Tic Tac Toe in C++

A beginner-friendly console Tic Tac Toe game written in standard C++11, with a computer opponent you cannot beat.

![C++11](https://img.shields.io/badge/C%2B%2B-11-blue.svg)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)
![Release](https://img.shields.io/github/v/release/hadimerajx/cpp-tic-tac-toe-game)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)

</div>

## Play now (Windows, no installation)

1. Open the [download page](https://github.com/hadimerajx/cpp-tic-tac-toe-game/blob/main/download/tictactoe.exe).
2. Click the **Download raw file** button (the download arrow, top right of the file box).
3. Double-click `tictactoe.exe` and play.

Windows may show a "protected your PC" warning because the file is not signed. Click **More info**, then **Run anyway**.

## Table of contents
- [Features](#features)
- [Screenshots](#screenshots)
- [Game rules](#game-rules)
- [Build from source](#build-from-source)
- [Project structure](#project-structure)
- [Programming concepts](#programming-concepts)
- [Testing](#testing)
- [Documentation](#documentation)
- [Future improvements](#future-improvements)
- [Author](#author)

## Features
- Player vs Player and Player vs Computer
- Easy computer (random moves) and Hard computer (minimax algorithm, cannot be beaten)
- Choose who moves first against the computer
- Winner and draw detection
- Input validation: letters, symbols, empty input and taken cells are handled
- Restart, return to menu, or exit at any time
- Scoreboard saved to `scores.txt` and loaded on the next start
- Built-in instructions

## Screenshots

| Main menu | A finished game |
|---|---|
| ![Menu](screenshots/menu.png) | ![Game](screenshots/game.png) |

## Game rules
1. The board has nine cells numbered 1 to 9.
2. Players take turns, X first, and type the number of an empty cell.
3. Three of the same symbol in a row, column or diagonal wins.
4. If the board fills up with no winner, it is a draw.
5. Type 0 during a game to quit it.

## Build from source

**Download:** click **Code > Download ZIP** and extract it, or clone:
```bash
git clone https://github.com/hadimerajx/cpp-tic-tac-toe-game.git
cd cpp-tic-tac-toe-game
```

You need a compiler with C++11 support (g++).

**Windows** (MinGW-w64): double-click `build.bat`, or run
```bat
g++ -std=c++11 -Iinclude src/main.cpp src/game.cpp src/ai.cpp src/score.cpp src/input.cpp -o tictactoe.exe
tictactoe.exe
```

**Linux / macOS:**
```bash
make
./tictactoe
```

## Project structure
```
cpp-tic-tac-toe-game/
├── src/          source files (main, game, ai, score, input)
├── include/      header files
├── tests/        automatic tests
├── docs/         test report
├── screenshots/  images used in this README
├── Makefile
├── build.bat
└── *.md          documentation
```

## Programming concepts
Variables and data types, conditions, loops, functions, 1D and 2D arrays, structures, pointers and references, recursion (minimax), file handling and input validation.

## Testing
Run `make test`. The tests check all 8 winning lines for both players, draws, illegal moves, bad input, score saving and loading, and play every possible human move against the Hard computer to confirm it never loses. See [docs/TESTING.md](docs/TESTING.md).

## Documentation
- [Code explanation](CODE_EXPLANATION.md): every file, function and algorithm explained
- [Viva preparation](VIVA_PREPARATION.md): practice questions and answers
- [Testing report](docs/TESTING.md)
- [Contributing](CONTRIBUTING.md) and [Changelog](CHANGELOG.md)

## Future improvements
- Player names
- A medium difficulty level
- Larger boards
- A graphical interface

## Author
**Hadi Meraj**
GitHub: [@hadimerajx](https://github.com/hadimerajx)
University: [Your University] | Roll number: [Your Roll Number]

## License
Released under the [MIT License](LICENSE).
