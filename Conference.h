#ifndef CONFERENCE_H
#define CONFERENCE_H

#include "Base.h"

class Conference {
private:
    Base** items;
    int count;
    int capacity;

    void grow();

public:
    Conference();
    Conference(const Conference& other);
    ~Conference();

    Conference& operator=(const Conference& other);
    Base* operator[](int index) const;

    int getCount() const;

    void add(Base* item);
    void remove(int index);
    void clear();
    void printAll() const;

    void saveToFile(const char* filename) const;
    void loadFromFile(const char* filename);
};

#endif