#ifndef COLORS_H
#define COLORS_H

#include <iostream>
#include <string>

using namespace std;

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

static inline void printColored(const string& msg, const string& color = RESET) {
    cout << color << msg << RESET << endl;
}

#endif
