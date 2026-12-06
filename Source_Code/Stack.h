#ifndef STACK_H
#define STACK_H

#include "Models.h"

class Stack {
private:
    int items[CAPACITY];
    int topIndex;

public:
    Stack();
    bool isEmpty();
    bool isFull();
    bool push(int id);
    int pop();
    int peek();
    int size();
    int get(int index);
};

#endif
