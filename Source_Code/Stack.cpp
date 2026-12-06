#include "Stack.h"
#include <iostream>
using namespace std;

Stack::Stack() {
    topIndex = -1;
}

// ---------- isEmpty / isFull ----------
bool Stack::isEmpty() {
    return topIndex == -1;
}

bool Stack::isFull() {
    return topIndex == CAPACITY - 1;
}

// ---------- push ----------
bool Stack::push(int id) {
    if (isFull()) {
        cout << "Stack overflow\n";
        return false;
    }
    topIndex++;
    items[topIndex] = id;
    return true;
}

// ---------- pop ----------
int Stack::pop() {
    if (isEmpty()) {
        cout << "Stack underflow\n";
        return -1;
    }
    int id = items[topIndex];
    topIndex--;
    return id;
}

// ---------- peek ----------
int Stack::peek() {
    if (isEmpty())
        return -1;
    return items[topIndex];
}

// ---------- size ----------
int Stack::size() {
    return topIndex + 1;
}

// ---------- get ----------
int Stack::get(int index) {
    if (index < 0 || index > topIndex)
        return -1;
    return items[topIndex - index];
}
