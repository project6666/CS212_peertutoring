#ifndef PLATFORM_H
#define PLATFORM_H

#include "Models.h"
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"
#include "BST.h"

class Platform {
private:
    LinkedList tutorList;
    BinarySearchTree requestTree;
    Queue pendingQueue;
    Stack sessionHistory;

    void addTutor();
    void updateTutor();
    void removeTutor();

    void addRequest();
    void updateRequest();
    void cancelPending();
    void findRequest();
    void listRequests();

    void showPending();
    void completeNext();

    void showHistory();
    void showLatestSession();
    void undoLastSession();

    void tutorsBySubject();
    void sortTutors();
    void searchTutorByName();
    void showCounts();

public:
    void menu();
};

#endif
