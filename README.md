# C++ Tic Tac Toe

A beginner-friendly console Tic Tac Toe game in standard C++11, made as a Programming Fundamentals project.

## Features
- Player vs Player and Player vs Computer
- Easy (random) and Hard (minimax, unbeatable) computer
- Win and draw detection, input validation, restart, exit
- Scoreboard saved to `scores.txt`
- Built-in instructions

## Technologies
C++11, the standard library, g++, Make.

## Screenshots
![Menu](screenshots/menu.png)
![A finished game](screenshots/game.png)

(Images rendered from real program output.)

## Download
**ZIP:** on the repository page click **Code > Download ZIP**, then extract it.

**Git:**
```bash
git clone https://github.com/YOUR_USERNAME/cpp-tic-tac-toe-game.git
cd cpp-tic-tac-toe-game
```

## Requirements
g++ with C++11 support. Windows: install MinGW-w64 (for example through MSYS2). Linux: `sudo apt install g++ make`. macOS: `xcode-select --install`.

## Compile and run
Run these commands inside the project folder.

**Windows** (or double-click `build.bat`):
```bat
g++ -std=c++11 -Iinclude src/main.cpp src/game.cpp src/ai.cpp src/score.cpp src/input.cpp -o tictactoe.exe
tictactoe.exe
```
**Linux / macOS:**
```bash
make
./tictactoe
```
**Tests (Linux / macOS):** `make test`

## Project structure
```
src/          source code
include/      header files
tests/        automatic tests
docs/         test report
screenshots/  images
```

## Game rules
Players take turns placing X and O on a 3x3 grid. Three in a row, column or diagonal wins. A full grid with no line is a draw. Type 0 to quit a game.

## Programming concepts
Variables, conditions, loops, functions, 1D and 2D arrays, structures, pointers, references, recursion, file handling.

## Future improvements
Player names, larger boards, a medium difficulty, a graphical interface.

## Documentation
[Code explanation](CODE_EXPLANATION.md) · [Viva preparation](VIVA_PREPARATION.md) · [Testing](docs/TESTING.md)

## Author
[Your Name] - [University] - [Roll Number]

## License
[MIT](LICENSE)
