#ifndef SPEAKER_H
#define SPEAKER_H

#include "Base.h"

class Speaker : public Base {
private:
    char* organization;
    char* topic;
    char* annotation;

public:
    Speaker();
    Speaker(const char* name, const char* organization,
            const char* topic, const char* annotation);
    Speaker(const Speaker& other);
    ~Speaker() override;

    const char* getOrganization() const;
    const char* getTopic() const;
    const char* getAnnotation() const;
    void setOrganization(const char* value);
    void setTopic(const char* value);
    void setAnnotation(const char* value);

    Speaker& operator=(const Speaker& other);
    bool operator==(const Speaker& other) const;

    void print() const override;
    void input() override;
    void save(std::ofstream& out) const override;
    void load(std::ifstream& in) override;
    int getType() const override;
};

#endif