#ifndef UTIL_H
#define UTIL_H

// ANSI terminal colours. Return to cyan after feedback; reset before exiting.
const char COLOR_RESET[] = "\033[0m";
const char COLOR_RED[] = "\033[31m";
const char COLOR_GREEN[] = "\033[32m";
const char COLOR_YELLOW[] = "\033[33m";
const char COLOR_CYAN[] = "\033[0;36m";
const char COLOR_HEADING[] = "\033[1;31m";
const char COLOR_BAND_TITLE[] = "\033[1;30;46m";   // Black on cyan
const char COLOR_BAND_COMMANDS[] = "\033[1;97;44m"; // White on blue
const char COLOR_BAND_WIN[] = "\033[1;30;42m";     // Black on green
const char COLOR_BAND_LOSS[] = "\033[1;97;41m";    // White on red
const char COLOR_BAND_EXIT[] = "\033[1;30;43m";    // Black on yellow

// Helper utilities for clamping, string comparisons, and screen control
int clampInt(int val, int minVal, int maxVal);
void trimWhitespace(char* str);
bool stringEquals(const char* a, const char* b);
void printHeader(const char* title);
void printBand(const char* title, const char* color);
void clearScreen();

#endif // UTIL_H
