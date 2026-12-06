#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include "Conference.h"
#include "Speaker.h"
#include "Administration.h"
#include "Program.h"
#include "ConferenceException.h"
#include "Utils.h"

static int readInt(const char* prompt) {
    char buf[256];
    std::cout << prompt;
    readLine(std::cin, buf, 256);
    char* end;
    long v = strtol(buf, &end, 10);
    if (buf[0] == '\0' || *end != '\0')
        throw ConferenceException("Ошибка: нужно ввести целое число");
    return (int)v;
}

static void addItem(Conference& conf) {
    std::cout << "Что добавить?\n"
              << "1 - Выступающий\n"
              << "2 - Администрация\n"
              << "3 - Программа\n";
    int t = readInt("Ваш выбор: ");
    Base* obj = nullptr;
    if (t == 1) obj = new Speaker();
    else if (t == 2) obj = new Administration();
    else if (t == 3) obj = new Program();
    else throw ConferenceException("Ошибка: нет такого типа объекта");

    try {
        obj->input();
        conf.add(obj);
    }
    catch (...) {
        delete obj;
        throw;
    }
    std::cout << "Объект добавлен\n";
}

static void removeItem(Conference& conf) {
    conf.printAll();
    if (conf.getCount() == 0) return;
    int n = readInt("Номер элемента для удаления: ");
    conf.remove(n - 1);
    std::cout << "Объект удалён\n";
}

static void editItem(Conference& conf) {
    conf.printAll();
    if (conf.getCount() == 0) return;
    int n = readInt("Номер элемента для изменения: ");
    Base* obj = conf[n - 1];
    std::cout << "Введите новые данные:\n";
    obj->input();
    std::cout << "Данные изменены\n";
}

static void saveItems(const Conference& conf) {
    char name[256];
    std::cout << "Имя файла для сохранения: ";
    readLine(std::cin, name, 256);
    checkNotEmpty(name, "имя файла");
    conf.saveToFile(name);
    std::cout << "Сохранено\n";
}

static void loadItems(Conference& conf) {
    char name[256];
    std::cout << "Имя файла для загрузки: ";
    readLine(std::cin, name, 256);
    checkNotEmpty(name, "имя файла");
    conf.loadFromFile(name);
    std::cout << "Загружено\n";
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Conference conf;
    bool running = true;

    while (running) {
        std::cout << "\n===== МЕНЮ =====\n"
                  << "1 - Добавить объект\n"
                  << "2 - Удалить объект\n"
                  << "3 - Показать все объекты\n"
                  << "4 - Изменить объект\n"
                  << "5 - Сохранить в файл\n"
                  << "6 - Загрузить из файла\n"
                  << "0 - Выход\n";
        try {
            int choice = readInt("Ваш выбор: ");
            switch (choice) {
            case 1: addItem(conf); break;
            case 2: removeItem(conf); break;
            case 3: conf.printAll(); break;
            case 4: editItem(conf); break;
            case 5: saveItems(conf); break;
            case 6: loadItems(conf); break;
            case 0: running = false; break;
            default: std::cout << "Нет такого пункта меню\n";
            }
        }
        catch (const ConferenceException& e) {
            std::cout << e.what() << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "Системная ошибка: " << e.what() << "\n";
        }
        if (std::cin.eof()) running = false;
    }
    return 0;
}