#ifndef PROGRAM_H
#define PROGRAM_H

#include "Base.h"

class Program : public Base {
private:
    char* day;    // день
    char* time;   // время выступлений

public:
    Program();
    Program(const char* name, const char* day, const char* time);
    Program(const Program& other);
    ~Program() override;

    const char* getDay() const;
    const char* getTime() const;
    void setDay(const char* value);
    void setTime(const char* value);

    Program& operator=(const Program& other);
    bool operator==(const Program& other) const;

    void print() const override;
    void input() override;
    void save(std::ofstream& out) const override;
    void load(std::ifstream& in) override;
    int getType() const override;
};

#endif