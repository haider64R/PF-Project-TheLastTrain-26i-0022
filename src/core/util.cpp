#include "util.h"
#include <iostream>
#include <iomanip>
using namespace std;

int clampInt(int n , int minimum , int maximum){
    return (n<minimum)?minimum : (n>maximum)? maximum : n;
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

void printHeader(const char*title){
    cout<<endl;
    cout<<"///====================\\\\\\"<<endl;
    cout << setw(19)<< title<< endl;
    cout<<"///====================\\\\\\"<<endl;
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
