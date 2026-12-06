#define _CRT_SECURE_NO_WARNINGS
#include "Administration.h"
#include "Utils.h"
#include <cstring>

Administration::Administration() : Base() {
    position = copyString("");
    responsibility = copyString("");
    std::cout << "[Administration] Вызван конструктор без параметров\n";
}

Administration::Administration(const char* name, const char* position,
                               const char* responsibility) : Base(name) {
    this->position = copyString(position);
    this->responsibility = copyString(responsibility);
    std::cout << "[Administration] Вызван конструктор с параметрами\n";
}

Administration::Administration(const Administration& other) : Base(other) {
    position = copyString(other.position);
    responsibility = copyString(other.responsibility);
    std::cout << "[Administration] Вызван конструктор копирования\n";
}

Administration::~Administration() {
    delete[] position;
    delete[] responsibility;
    std::cout << "[Administration] Вызван деструктор\n";
}

const char* Administration::getPosition() const { return position; }
const char* Administration::getResponsibility() const { return responsibility; }

void Administration::setPosition(const char* value) {
    checkNotEmpty(value, "должность");
    char* tmp = copyString(value);
    delete[] position;
    position = tmp;
}

void Administration::setResponsibility(const char* value) {
    checkNotEmpty(value, "область ответственности");
    char* tmp = copyString(value);
    delete[] responsibility;
    responsibility = tmp;
}

Administration& Administration::operator=(const Administration& other) {
    if (this != &other) {
        Base::operator=(other);
        char* p = copyString(other.position);
        char* r = copyString(other.responsibility);
        delete[] position;
        delete[] responsibility;
        position = p;
        responsibility = r;
    }
    return *this;
}

bool Administration::operator==(const Administration& other) const {
    return strcmp(name, other.name) == 0 &&
           strcmp(position, other.position) == 0 &&
           strcmp(responsibility, other.responsibility) == 0;
}

void Administration::print() const {
    std::cout << "[Администрация]\n"
              << "  ФИО: " << name << "\n"
              << "  Должность: " << position << "\n"
              << "  Область ответственности: " << responsibility << "\n";
}

void Administration::input() {
    char buf[1024];

    std::cout << "ФИО: ";
    readLine(std::cin, buf, 1024);
    setName(buf);

    std::cout << "Должность: ";
    readLine(std::cin, buf, 1024);
    setPosition(buf);

    std::cout << "Область ответственности: ";
    readLine(std::cin, buf, 1024);
    setResponsibility(buf);
}

void Administration::save(std::ofstream& out) const {
    out << getType() << '\n'
        << name << '\n'
        << position << '\n'
        << responsibility << '\n';
}

void Administration::load(std::ifstream& in) {
    char buf[1024];
    readLine(in, buf, 1024);
    setName(buf);
    readLine(in, buf, 1024);
    setPosition(buf);
    readLine(in, buf, 1024);
    setResponsibility(buf);
}

int Administration::getType() const { return 2; }