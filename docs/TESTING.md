# Test Report
Environment: Ubuntu 24.04, g++ 13.3, `-std=c++11 -Wall -Wextra -pedantic -Werror` (game build, no warnings).

`make test`: 34/34 checks passed (8 winning lines for X and for O, draw, illegal moves, bad input, save/load, missing and damaged files). The hard computer was run against every possible human move with either side starting: 642 games, 0 losses.

Scripted play: both modes, both difficulties, restart, draw (PvP), taken cell, invalid menu input, score persistence between runs, closed input.

Not tested: compiling or running on Windows or macOS.
