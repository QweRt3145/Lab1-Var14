#define _CRT_SECURE_NO_WARNINGS
#include "Program.h"
#include "Utils.h"
#include <cstring>

Program::Program() : Base() {
    day = copyString("");
    time = copyString("");
    std::cout << "[Program] Вызван конструктор без параметров\n";
}

Program::Program(const char* name, const char* day, const char* time) : Base(name) {
    this->day = copyString(day);
    this->time = copyString(time);
    std::cout << "[Program] Вызван конструктор с параметрами\n";
}

Program::Program(const Program& other) : Base(other) {
    day = copyString(other.day);
    time = copyString(other.time);
    std::cout << "[Program] Вызван конструктор копирования\n";
}

Program::~Program() {
    delete[] day;
    delete[] time;
    std::cout << "[Program] Вызван деструктор\n";
}

const char* Program::getDay() const { return day; }
const char* Program::getTime() const { return time; }

void Program::setDay(const char* value) {
    checkNotEmpty(value, "день");
    char* tmp = copyString(value);
    delete[] day;
    day = tmp;
}

void Program::setTime(const char* value) {
    checkNotEmpty(value, "время");
    char* tmp = copyString(value);
    delete[] time;
    time = tmp;
}

Program& Program::operator=(const Program& other) {
    if (this != &other) {
        Base::operator=(other);
        char* d = copyString(other.day);
        char* t = copyString(other.time);
        delete[] day;
        delete[] time;
        day = d;
        time = t;
    }
    return *this;
}

bool Program::operator==(const Program& other) const {
    return strcmp(name, other.name) == 0 &&
           strcmp(day, other.day) == 0 &&
           strcmp(time, other.time) == 0;
}

void Program::print() const {
    std::cout << "[Программа]\n"
              << "  Наименование: " << name << "\n"
              << "  День: " << day << "\n"
              << "  Время выступлений: " << time << "\n";
}

void Program::input() {
    char buf[1024];

    std::cout << "Наименование: ";
    readLine(std::cin, buf, 1024);
    setName(buf);

    std::cout << "День: ";
    readLine(std::cin, buf, 1024);
    setDay(buf);

    std::cout << "Время выступлений: ";
    readLine(std::cin, buf, 1024);
    setTime(buf);
}

void Program::save(std::ofstream& out) const {
    out << getType() << '\n'
        << name << '\n'
        << day << '\n'
        << time << '\n';
}

void Program::load(std::ifstream& in) {
    char buf[1024];
    readLine(in, buf, 1024);
    setName(buf);
    readLine(in, buf, 1024);
    setDay(buf);
    readLine(in, buf, 1024);
    setTime(buf);
}

int Program::getType() const { return 3; }