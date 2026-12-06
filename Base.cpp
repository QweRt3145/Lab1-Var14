#define _CRT_SECURE_NO_WARNINGS
#include "Base.h"
#include "Utils.h"
#include <cstring>

Base::Base() {
    name = copyString("");
    std::cout << "[Base] Вызван конструктор без параметров\n";
}

Base::Base(const char* name) {
    this->name = copyString(name);
    std::cout << "[Base] Вызван конструктор с параметрами\n";
}

Base::Base(const Base& other) {
    name = copyString(other.name);
    std::cout << "[Base] Вызван конструктор копирования\n";
}

Base::~Base() {
    delete[] name;
    std::cout << "[Base] Вызван деструктор\n";
}

const char* Base::getName() const {
    return name;
}

void Base::setName(const char* newName) {
    checkNotEmpty(newName, "имя/название");
    char* tmp = copyString(newName);
    delete[] name;
    name = tmp;
}

Base& Base::operator=(const Base& other) {
    if (this != &other) {
        char* tmp = copyString(other.name);
        delete[] name;
        name = tmp;
    }
    return *this;
}