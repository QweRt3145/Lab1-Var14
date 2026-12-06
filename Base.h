#ifndef BASE_H
#define BASE_H

#include <iostream>
#include <fstream>

class Base {
protected:
    char* name;                      // ФИО или название (динамическая строка)

public:
    Base();                          // без параметров
    Base(const char* name);          // с параметрами
    Base(const Base& other);         // копирования
    virtual ~Base();                 // виртуальный деструктор

    const char* getName() const;     // get
    void setName(const char* name);  // set

    Base& operator=(const Base& other);   // перегрузка оператора

    virtual void print() const = 0;                  // вывод на экран
    virtual void input() = 0;                        // ввод с клавиатуры
    virtual void save(std::ofstream& out) const = 0; // запись в файл
    virtual void load(std::ifstream& in) = 0;        // чтение из файла
    virtual int getType() const = 0;                 // тип объекта (1, 2, 3)
};

#endif