#define _CRT_SECURE_NO_WARNINGS
#include <cstdlib>
#include <fstream>
#include "Conference.h"
#include "Speaker.h"
#include "Administration.h"
#include "Program.h"
#include "ConferenceException.h"
#include "Utils.h"

// Создаёт копию объекта нужного типа
static Base* cloneItem(const Base* src) {
    switch (src->getType()) {
    case 1: return new Speaker(*static_cast<const Speaker*>(src));
    case 2: return new Administration(*static_cast<const Administration*>(src));
    case 3: return new Program(*static_cast<const Program*>(src));
    }
    throw ConferenceException("Ошибка: неизвестный тип объекта");
}

Conference::Conference() {
    capacity = 4;
    count = 0;
    items = new Base*[capacity];
    std::cout << "[Conference] Вызван конструктор без параметров\n";
}

Conference::Conference(const Conference& other) {
    capacity = other.capacity;
    count = 0;
    items = new Base*[capacity];
    for (int i = 0; i < other.count; i++) {
        items[i] = cloneItem(other.items[i]);
        count++;
    }
    std::cout << "[Conference] Вызван конструктор копирования\n";
}

Conference::~Conference() {
    for (int i = 0; i < count; i++)
        delete items[i];
    delete[] items;
    std::cout << "[Conference] Вызван деструктор\n";
}

Conference& Conference::operator=(const Conference& other) {
    if (this != &other) {
        clear();
        for (int i = 0; i < other.count; i++)
            add(cloneItem(other.items[i]));
    }
    return *this;
}

Base* Conference::operator[](int index) const {
    if (index < 0 || index >= count)
        throw ConferenceException("Ошибка: неверный номер элемента");
    return items[index];
}

int Conference::getCount() const { return count; }

void Conference::grow() {
    int newCap = capacity * 2;
    Base** tmp = new Base*[newCap];
    for (int i = 0; i < count; i++)
        tmp[i] = items[i];
    delete[] items;
    items = tmp;
    capacity = newCap;
}

void Conference::add(Base* item) {
    if (item == nullptr)
        throw ConferenceException("Ошибка: нельзя добавить пустой объект");
    if (count == capacity)
        grow();
    items[count++] = item;
}

void Conference::remove(int index) {
    if (index < 0 || index >= count)
        throw ConferenceException("Ошибка: неверный номер элемента для удаления");
    delete items[index];
    for (int i = index; i < count - 1; i++)
        items[i] = items[i + 1];
    count--;
}

void Conference::clear() {
    for (int i = 0; i < count; i++)
        delete items[i];
    count = 0;
}

void Conference::printAll() const {
    if (count == 0) {
        std::cout << "Конференция пуста\n";
        return;
    }
    for (int i = 0; i < count; i++) {
        std::cout << "--- Элемент №" << (i + 1) << " ---\n";
        items[i]->print();
    }
}

void Conference::saveToFile(const char* filename) const {
    std::ofstream out(filename);
    if (!out.is_open())
        throw ConferenceException("Ошибка: не удалось открыть файл для записи");
    out << count << '\n';
    for (int i = 0; i < count; i++)
        items[i]->save(out);
    if (!out.good())
        throw ConferenceException("Ошибка: сбой при записи в файл");
}

void Conference::loadFromFile(const char* filename) {
    std::ifstream in(filename);
    if (!in.is_open())
        throw ConferenceException("Ошибка: файл не найден или не открывается");

    char buf[1024];
    readLine(in, buf, 1024);
    int n = atoi(buf);
    if (n < 0)
        throw ConferenceException("Ошибка: в файле неверное количество элементов");

    // Читаем во временный контейнер: если файл битый, текущие данные не потеряются
    Conference tmp;
    for (int i = 0; i < n; i++) {
        readLine(in, buf, 1024);
        int type = atoi(buf);
        Base* obj = nullptr;
        if (type == 1) obj = new Speaker();
        else if (type == 2) obj = new Administration();
        else if (type == 3) obj = new Program();
        else throw ConferenceException("Ошибка: в файле неизвестный тип объекта");

        try {
            obj->load(in);
        }
        catch (...) {
            delete obj;
            throw;
        }
        tmp.add(obj);
    }

    clear();
    for (int i = 0; i < tmp.count; i++) {
        add(tmp.items[i]);
        tmp.items[i] = nullptr;   // передали владение, tmp не должен их удалить
    }
    tmp.count = 0;
}