# Viva Preparation

## Common questions

**1. What is your project?**
A console Tic Tac Toe game in C++11 with two modes, a scoreboard and saved scores.

**2. Why did you use arrays?**
To store many values of the same type under one name.

**3. Why a 2D array?**
The board has rows and columns, and a 2D array matches that shape.

**4. How is position 1-9 converted to row and column?**
row = (position-1)/3, col = (position-1)%3.

**5. What is a function?**
A named block of code that does one job.

**6. Why did you use functions?**
To avoid repeated code and make the program easy to read and test.

**7. What is a structure?**
A user-defined type that groups related data.

**8. Which structures are in your project?**
Board and Scoreboard.

**9. What is a pointer?**
A variable that stores the address of another variable.

**10. Where did you use pointers?**
In recordResult (int* counter) and in checkWinner (pointer to a row).

**11. What does & mean in int& x?**
x is a reference, another name for the original variable.

**12. What does & mean in &scores.xWins?**
It gives the address of that variable.

**13. Why use const Board&?**
To avoid copying and to prevent the function changing the board.

**14. What is file handling?**
Reading from and writing to files so data stays after the program ends.

**15. Which classes did you use for files?**
ifstream for reading and ofstream for writing.

**16. What if the score file is missing?**
Scores start at zero and the file is created when a score is saved.

**17. What if the score file is damaged?**
loadScores returns false and the scores stay zero.

**18. How do you check for a winner?**
checkWinner tests 3 rows, 3 columns and 2 diagonals.

**19. How do you detect a draw?**
The board is full and there is no winner.

**20. How do turns change?**
turn = (turn == 'X') ? 'O' : 'X';

**21. What happens if a cell is taken?**
makeMove returns false and the same player chooses again.

**22. How do you handle letters as input?**
The line is read with getline and parsed with istringstream; bad text is rejected.

**23. Why not use cin >> number directly?**
Letters would put cin in a failed state and could cause an endless loop.

**24. How does the Hard computer work?**
It uses minimax: it tries all possible futures and picks the best move.

**25. How does the Easy computer work?**
It picks a random free cell.

**26. What is recursion?**
A function calling itself.

**27. Where is recursion used?**
In minimax.

**28. What stops the recursion?**
A win for either side or a full board.

**29. Which loops did you use?**
for, while and do-while.

**30. Why do-while for the menu?**
The menu must appear at least once.

**31. Why switch in main?**
It is clearer than many if-else statements for menu options.

**32. What is the difference between = and ==?**
= assigns a value; == compares two values.

**33. What does break do?**
It leaves the nearest loop or switch.

**34. What does continue do?**
It skips to the next repetition of the loop.

**35. Why use header files?**
To share declarations between source files.

**36. What is an include guard?**
Code that stops a header from being included twice.

**37. Why srand(time(nullptr))?**
So random moves differ on each run.

**38. What is nullptr?**
A pointer value that points to nothing. It was added in C++11.

**39. Why did you use constants like SIZE and EMPTY?**
They give names to fixed values and make code readable.

**40. How did you test the project?**
With a test program for wins, draws, input, files and all games against the hard AI, plus scripted play.

## Challenging questions

**C1. Why does minimax undo each move?**
The same board is reused for the next trial, so it must be restored.

**C2. Why does getBestMove take the board by value, but minimax by reference?**
getBestMove works on its own copy so the real board is safe. minimax changes that copy and undoes it, which avoids copying at every step.

**C3. Why 10 - depth instead of just 10?**
So the computer prefers the quickest win and, when losing, delays the loss.

**C4. How many games are possible, and is this fast enough?**
At most 9! = 362,880 move orders, fewer because games end early. A modern computer handles this quickly.

**C5. Would this work for a 4x4 board just by changing SIZE?**
No. checkWinner, the draw test data and the menu assume 3, and full minimax would be far too slow without improvements such as alpha-beta pruning.

**C6. Why check for a winner before checking for a draw?**
The ninth move can both fill the board and win.

**C7. Why read scores into temp first?**
So a half-read damaged file does not leave wrong values.

**C8. Is the pointer in checkWinner or recordResult really necessary?**
No. They could be written without pointers. They are used because they shorten the code and show how pointers work.

**C9. How can you say the Hard computer never loses?**
The test tries every possible human move, with either side starting, and counts zero computer losses.

**C10. What are the limitations?**
Console only, scores are plain text that a user can edit, and no player names.

## Tip
Be ready to open `checkWinner`, `playRound` and `minimax` and explain them line by line in your own words.
