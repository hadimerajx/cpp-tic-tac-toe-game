@echo off
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/game.cpp src/ai.cpp src/score.cpp src/input.cpp -o tictactoe.exe
if errorlevel 1 (pause & exit /b 1)
tictactoe.exe
pause
