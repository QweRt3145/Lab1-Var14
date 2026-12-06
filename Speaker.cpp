#define _CRT_SECURE_NO_WARNINGS
#include "Speaker.h"
#include "Utils.h"
#include <cstring>

Speaker::Speaker() : Base() {
    organization = copyString("");
    topic = copyString("");
    annotation = copyString("");
    std::cout << "[Speaker] Вызван конструктор без параметров\n";
}

Speaker::Speaker(const char* name, const char* organization,
                 const char* topic, const char* annotation) : Base(name) {
    this->organization = copyString(organization);
    this->topic = copyString(topic);
    this->annotation = copyString(annotation);
    std::cout << "[Speaker] Вызван конструктор с параметрами\n";
}

Speaker::Speaker(const Speaker& other) : Base(other) {
    organization = copyString(other.organization);
    topic = copyString(other.topic);
    annotation = copyString(other.annotation);
    std::cout << "[Speaker] Вызван конструктор копирования\n";
}

Speaker::~Speaker() {
    delete[] organization;
    delete[] topic;
    delete[] annotation;
    std::cout << "[Speaker] Вызван деструктор\n";
}

const char* Speaker::getOrganization() const { return organization; }
const char* Speaker::getTopic() const { return topic; }
const char* Speaker::getAnnotation() const { return annotation; }

void Speaker::setOrganization(const char* value) {
    checkNotEmpty(value, "организация/ВУЗ");
    char* tmp = copyString(value);
    delete[] organization;
    organization = tmp;
}

void Speaker::setTopic(const char* value) {
    checkNotEmpty(value, "доклад");
    char* tmp = copyString(value);
    delete[] topic;
    topic = tmp;
}

void Speaker::setAnnotation(const char* value) {
    checkNotEmpty(value, "аннотация");
    char* tmp = copyString(value);
    delete[] annotation;
    annotation = tmp;
}

Speaker& Speaker::operator=(const Speaker& other) {
    if (this != &other) {
        Base::operator=(other);
        char* o = copyString(other.organization);
        char* t = copyString(other.topic);
        char* a = copyString(other.annotation);
        delete[] organization;
        delete[] topic;
        delete[] annotation;
        organization = o;
        topic = t;
        annotation = a;
    }
    return *this;
}

bool Speaker::operator==(const Speaker& other) const {
    return strcmp(name, other.name) == 0 &&
           strcmp(organization, other.organization) == 0 &&
           strcmp(topic, other.topic) == 0;
}

void Speaker::print() const {
    std::cout << "[Выступающий]\n"
              << "  ФИО: " << name << "\n"
              << "  Организация/ВУЗ: " << organization << "\n"
              << "  Доклад: " << topic << "\n"
              << "  Аннотация: " << annotation << "\n";
}

void Speaker::input() {
    char buf[1024];

    std::cout << "ФИО: ";
    readLine(std::cin, buf, 1024);
    setName(buf);

    std::cout << "Организация/ВУЗ: ";
    readLine(std::cin, buf, 1024);
    setOrganization(buf);

    std::cout << "Доклад: ";
    readLine(std::cin, buf, 1024);
    setTopic(buf);

    std::cout << "Аннотация: ";
    readLine(std::cin, buf, 1024);
    setAnnotation(buf);
}

void Speaker::save(std::ofstream& out) const {
    out << getType() << '\n'
        << name << '\n'
        << organization << '\n'
        << topic << '\n'
        << annotation << '\n';
}

void Speaker::load(std::ifstream& in) {
    char buf[1024];
    readLine(in, buf, 1024);
    setName(buf);
    readLine(in, buf, 1024);
    setOrganization(buf);
    readLine(in, buf, 1024);
    setTopic(buf);
    readLine(in, buf, 1024);
    setAnnotation(buf);
}

int Speaker::getType() const { return 1; }