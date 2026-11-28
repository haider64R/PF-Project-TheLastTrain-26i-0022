#include "util.h"
#include <iostream>

using namespace std;

int clampInt(int n , int minimum , int maximum){
    int value;
    if (n<minimum) value = minimum;
    else{
        if (n>maximum) value = maximum;
        else value = n;
    }
    return value;
}
// Primitive helper utilities, clamping, and screen control

bool stringEquals(const char*a ,const char*b){
    bool exit = false;
    bool same = true;
    int i = 0;
    while(!exit && same){
        if (a[i]=='\0' ||b[i]=='\0' ) exit = true;
        if(a[i]!=b[i]) same = false;
        i++;
    }
    return same;
}

void printHeader(const char* title) {
    cout << '\n';
    printBand(title, COLOR_BAND_COMMANDS);
}

void printBand(const char* title, const char* color) {
    const int width = 64;
    int length = 0;
    while (title[length] != '\0') length++;

    int padding = length < width ? width - length : 0;
    cout << color;
    for (int i = 0; i < padding / 2; i++) cout << ' ';
    cout << title;
    for (int i = padding / 2; i < padding; i++) cout << ' ';
    cout << COLOR_RESET << COLOR_CYAN << '\n';
}

void clearScreen() {
    cout << "\033[2J\033[H";
}

void trimWhitespace(char* str) {
    int counter = 0, length = 0;
    while (str[counter] != '\0' && (str[counter] == ' ' || str[counter] == '\t' || str[counter] == '\n' || str[counter] == '\r')) {
        counter++;}
    while (str[length] != '\0') {
        length++;}
    int last = length - 1;
    while (last >= counter && (str[last] == ' ' || str[last] == '\t' || str[last] == '\n' || str[last] == '\r')) {
        last--;}
    int destination = 0;

    for (int source = counter; source <= last; source++) {
        str[destination] = str[source];
        destination++;}

    str[destination] = '\0';
}

