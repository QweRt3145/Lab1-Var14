#define _CRT_SECURE_NO_WARNINGS
#include "Utils.h"
#include "ConferenceException.h"
#include <cstring>
#include <windows.h>

char* copyString(const char* s) {
    if (s == nullptr)
        throw ConferenceException("Ошибка: передан пустой указатель вместо строки");
    char* result = new char[strlen(s) + 1];
    strcpy(result, s);
    return result;
}

void checkNotEmpty(const char* s, const char* field) {
    if (s == nullptr || s[0] == '\0') {
        char msg[256];
        strcpy(msg, "Ошибка: поле не может быть пустым: ");
        strncat(msg, field, 200);
        throw ConferenceException(msg);
    }
}

void readLine(std::istream& in, char* buf, int size) {
    // Ввод с клавиатуры читаем через Windows API (корректно для кириллицы)
    if (&in == &std::cin) {
        wchar_t wbuf[1024];
        DWORD read = 0;
        HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
        DWORD mode;
        if (GetConsoleMode(h, &mode)) {
            // обычная консоль
            if (!ReadConsoleW(h, wbuf, 1023, &read, nullptr) || read == 0)
                throw ConferenceException("Ошибка: неожиданный конец ввода");
            while (read > 0 && (wbuf[read - 1] == L'\n' || wbuf[read - 1] == L'\r'))
                read--;
            wbuf[read] = L'\0';
            int n = WideCharToMultiByte(CP_UTF8, 0, wbuf, -1, buf, size, nullptr, nullptr);
            if (n == 0) {
                buf[size - 1] = '\0';   // строка слишком длинная, обрезаем
            }
            return;
        }
    }
    // чтение из файла (или перенаправленного ввода)
    in.getline(buf, size);
    if (in.eof() && in.gcount() == 0)
        throw ConferenceException("Ошибка: неожиданный конец ввода или файла");
    if (in.fail() && !in.eof()) {
        in.clear();
        in.ignore(10000, '\n');
    }
    // убрать символ возврата каретки, если файл сохранён в формате Windows
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\r')
        buf[len - 1] = '\0';
}