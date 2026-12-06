#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Models.h"

struct TutorNode {
    Tutor data;
    TutorNode* next;
};

class LinkedList {
private:
    TutorNode* head;
    int count;

public:
    LinkedList();
    ~LinkedList();
    bool isEmpty();
    int size();
    void insert(Tutor t);
    Tutor* find(int id);
    bool erase(int id);
    void display();
    void toArray(Tutor arr[]);
};

void printTutor(Tutor t);

#endif
