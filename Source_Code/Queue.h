#ifndef QUEUE_H
#define QUEUE_H

#include "Models.h"

class Queue {
private:
    int items[CAPACITY];
    int front;
    int rear;
    int count;

public:
    Queue();
    bool isEmpty();
    bool isFull();
    bool enqueue(int id);
    int dequeue();
    int getFront();
    int size();
    int get(int index);
    bool contains(int id);
    bool remove(int id);
};

#endif
