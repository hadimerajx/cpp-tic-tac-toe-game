#ifndef INPUT_H
#define INPUT_H

#include <string>

bool parseNumber(const std::string& text, int& number);
int readChoice(const std::string& prompt, int low, int high);

#endif
