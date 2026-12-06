#define _CRT_SECURE_NO_WARNINGS
#include "ConferenceException.h"
#include <cstring>

ConferenceException::ConferenceException(const char* msg) {
    strncpy(message, msg, 255);
    message[255] = '\0';
}

const char* ConferenceException::what() const noexcept {
    return message;
}