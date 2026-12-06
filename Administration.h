#ifndef ADMINISTRATION_H
#define ADMINISTRATION_H

#include "Base.h"

class Administration : public Base {
private:
    char* position;          // должность
    char* responsibility;    // область ответственности на конференции

public:
    Administration();
    Administration(const char* name, const char* position,
                   const char* responsibility);
    Administration(const Administration& other);
    ~Administration() override;

    const char* getPosition() const;
    const char* getResponsibility() const;
    void setPosition(const char* value);
    void setResponsibility(const char* value);

    Administration& operator=(const Administration& other);
    bool operator==(const Administration& other) const;

    void print() const override;
    void input() override;
    void save(std::ofstream& out) const override;
    void load(std::ifstream& in) override;
    int getType() const override;
};

#endif