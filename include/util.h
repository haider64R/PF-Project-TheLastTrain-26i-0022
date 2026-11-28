#ifndef UTIL_H
#define UTIL_H

// ANSI terminal colours. Return to cyan after feedback; reset before exiting.
const char COLOR_RESET[] = "\033[0m";
const char COLOR_RED[] = "\033[31m";
const char COLOR_GREEN[] = "\033[32m";
const char COLOR_YELLOW[] = "\033[33m";
const char COLOR_CYAN[] = "\033[0;36m";
const char COLOR_HEADING[] = "\033[1;31m";

// Helper utilities for clamping, string comparisons, and screen control
int clampInt(int val, int minVal, int maxVal);
void trimWhitespace(char* str);
bool stringEquals(const char* a, const char* b);
void printHeader(const char* title);
void clearScreen();

#endif // UTIL_H
