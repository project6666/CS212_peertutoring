#ifndef MODELS_H
#define MODELS_H

#include <string>
using namespace std;

const int CAPACITY = 100;

struct Tutor {
    int id;
    string name;
    string subject;
};

struct Request {
    int id;
    string student;
    string subject;
    bool completed;
    int tutorId;
};

#endif
