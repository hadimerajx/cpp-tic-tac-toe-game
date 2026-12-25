#include <cstdlib>
#include <iostream>
#include <sstream>
#include "input.h"

// True only if the text is exactly one whole number (spaces around it are fine).
bool parseNumber(const std::string& text, int& number) {
    std::istringstream stream(text);
    char extra;
    if (!(stream >> number)) {
        return false;           // letters, empty line, or too large
    }
    if (stream >> extra) {
        return false;           // something left over, e.g. "5abc" or "1.5"
    }
    return true;
}

// Keeps asking until the user types a number from low to high.
int readChoice(const std::string& prompt, int low, int high) {
    std::string line;
    int number = 0;

    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            // Input stream closed (Ctrl+D / Ctrl+Z): leave instead of looping forever.
            std::cout << "\nInput closed. Goodbye!\n";
            std::exit(0);
        }
        if (parseNumber(line, number) && number >= low && number <= high) {
            return number;
        }
        std::cout << "Invalid input. Enter a number from "
                  << low << " to " << high << ".\n";
    }
}
