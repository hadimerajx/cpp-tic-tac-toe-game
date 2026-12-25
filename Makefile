CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -Iinclude
CORE = src/game.cpp src/ai.cpp src/score.cpp src/input.cpp
HEADERS = include/game.h include/ai.h include/score.h include/input.h

all: tictactoe

tictactoe: src/main.cpp $(CORE) $(HEADERS)
	$(CXX) $(CXXFLAGS) src/main.cpp $(CORE) -o $@

run: tictactoe
	./tictactoe

test: tests/test_game.cpp $(CORE) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/test_game.cpp $(CORE) -o run_tests
	./run_tests

clean:
	rm -f tictactoe run_tests tictactoe.exe run_tests.exe

.PHONY: all run test clean
