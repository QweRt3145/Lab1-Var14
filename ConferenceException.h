#ifndef CONFERENCE_EXCEPTION_H
#define CONFERENCE_EXCEPTION_H

#include <exception>

class ConferenceException : public std::exception {
private:
    char message[256];

public:
    ConferenceException(const char* msg);
    const char* what() const noexcept override;
};

#endif