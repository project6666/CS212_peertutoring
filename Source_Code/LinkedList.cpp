#include "LinkedList.h"
#include <iostream>
using namespace std;

void printTutor(Tutor t) {
    cout << "ID: " << t.id << " | Name: " << t.name << " | Subject: " << t.subject << endl;
}

LinkedList::LinkedList() {
    head = NULL;
    count = 0;
}

LinkedList::~LinkedList() {
    while (head != NULL) {
        TutorNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// ---------- isEmpty / size ----------
bool LinkedList::isEmpty() {
    return head == NULL;
}

int LinkedList::size() {
    return count;
}

// ---------- insert at the end ----------
void LinkedList::insert(Tutor t) {
    TutorNode* newNode = new TutorNode;
    newNode->data = t;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    }
    else {
        TutorNode* last = head;
        while (last->next != NULL)
            last = last->next;
        last->next = newNode;
    }
    count++;
}

// ---------- find ----------
Tutor* LinkedList::find(int id) {
    TutorNode* current = head;
    while (current != NULL) {
        if (current->data.id == id)
            return &current->data;
        current = current->next;
    }
    return NULL;
}

// ---------- erase ----------
bool LinkedList::erase(int id) {
    TutorNode* current = head;
    TutorNode* previous = NULL;

    while (current != NULL) {
        if (current->data.id == id) {
            if (previous == NULL)
                head = current->next;
            else
                previous->next = current->next;
            delete current;
            count--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

// ---------- display ----------
void LinkedList::display() {
    if (head == NULL) {
        cout << "No tutors\n";
        return;
    }
    cout << "Tutors (" << count << "):\n";
    TutorNode* current = head;
    while (current != NULL) {
        printTutor(current->data);
        current = current->next;
    }
}

// ---------- toArray ----------
void LinkedList::toArray(Tutor arr[]) {
    int i = 0;
    TutorNode* current = head;
    while (current != NULL) {
        arr[i] = current->data;
        i++;
        current = current->next;
    }
}
