#include "Queue.h"
#include <iostream>
using namespace std;

Queue::Queue() {
    front = 0;
    rear = -1;
    count = 0;
}

// ---------- isEmpty / isFull ----------
bool Queue::isEmpty() {
    return count == 0;
}

bool Queue::isFull() {
    return count == CAPACITY;
}

// ---------- enqueue ----------
bool Queue::enqueue(int id) {
    if (isFull()) {
        cout << "Queue is full\n";
        return false;
    }
    rear = (rear + 1) % CAPACITY;
    items[rear] = id;
    count++;
    return true;
}

// ---------- dequeue ----------
int Queue::dequeue() {
    if (isEmpty()) {
        cout << "Queue is empty\n";
        return -1;
    }
    int id = items[front];
    front = (front + 1) % CAPACITY;
    count--;
    return id;
}

// ---------- getFront ----------
int Queue::getFront() {
    if (isEmpty())
        return -1;
    return items[front];
}

// ---------- size ----------
int Queue::size() {
    return count;
}

// ---------- get ----------
int Queue::get(int index) {
    if (index < 0 || index >= count)
        return -1;
    return items[(front + index) % CAPACITY];
}

// ---------- contains ----------
bool Queue::contains(int id) {
    for (int i = 0; i < count; i++) {
        if (get(i) == id)
            return true;
    }
    return false;
}

// ---------- remove ----------
bool Queue::remove(int id) {
    if (!contains(id))
        return false;
    int n = count;
    for (int i = 0; i < n; i++) {
        int x = dequeue();
        if (x != id)
            enqueue(x);
    }
    return true;
}
