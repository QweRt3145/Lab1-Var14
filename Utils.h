#ifndef UTILS_H
#define UTILS_H

#include <iostream>

char* copyString(const char* s);
void checkNotEmpty(const char* s, const char* field);
void readLine(std::istream& in, char* buf, int size);

#endif