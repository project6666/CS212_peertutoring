#include "Platform.h"
#include "Algorithms.h"
#include "InputValidation.h"
#include <iostream>
using namespace std;

// =====================================================
//                 tutors (Linked List)
// =====================================================

void Platform::addTutor() {
    Tutor t;
    t.id = readId("Enter tutor ID: ");
    if (tutorList.find(t.id) != NULL) {
        cout << "Error: tutor ID " << t.id << " already exists\n";
        return;
    }
    t.name = readLine("Enter tutor name: ");
    t.subject = readLine("Enter subject: ");
    tutorList.insert(t);
    cout << "Tutor added successfully\n";
}

void Platform::updateTutor() {
    if (tutorList.isEmpty()) {
        cout << "No tutors yet\n";
        return;
    }
    int id = readId("Enter tutor ID: ");
    Tutor* t = tutorList.find(id);
    if (t == NULL) {
        cout << "Tutor not found\n";
        return;
    }
    cout << "Current data: ";
    printTutor(*t);
    string name = readLine("Enter new name: ");
    string subject = readLine("Enter new subject: ");
    if (subject != t->subject && requestTree.usesTutor(id)) {
        cout << "Cannot change the subject: this tutor has completed sessions\n";
        return;
    }
    t->name = name;
    t->subject = subject;
    cout << "Tutor updated successfully\n";
}

void Platform::removeTutor() {
    if (tutorList.isEmpty()) {
        cout << "No tutors yet\n";
        return;
    }
    int id = readId("Enter tutor ID: ");
    if (tutorList.find(id) == NULL) {
        cout << "Tutor not found\n";
        return;
    }
    if (requestTree.usesTutor(id)) {
        cout << "Cannot delete: this tutor has completed sessions\n";
        return;
    }
    tutorList.erase(id);
    cout << "Tutor deleted successfully\n";
}

// =====================================================
//            requests (BST + pending Queue)
// =====================================================

void Platform::addRequest() {
    if (pendingQueue.isFull()) {
        cout << "Pending queue is full\n";
        return;
    }
    Request r;
    r.id = readId("Enter request ID: ");
    if (requestTree.find(r.id) != NULL) {
        cout << "Error: request ID " << r.id << " already exists\n";
        return;
    }
    r.student = readLine("Enter student name: ");
    r.subject = readLine("Enter subject: ");
    r.completed = false;
    r.tutorId = 0;
    requestTree.insert(r);
    pendingQueue.enqueue(r.id);
    cout << "Request added. Position in queue: " << pendingQueue.size() << endl;
}

void Platform::updateRequest() {
    if (requestTree.isEmpty()) {
        cout << "No requests yet\n";
        return;
    }
    int id = readId("Enter request ID: ");
    Request* r = requestTree.find(id);
    if (r == NULL) {
        cout << "Request not found\n";
        return;
    }
    if (r->completed) {
        cout << "Completed requests cannot be updated\n";
        return;
    }
    cout << "Current data: ";
    printRequest(*r);
    r->student = readLine("Enter new student name: ");
    r->subject = readLine("Enter new subject: ");
    cout << "Request updated successfully\n";
}

void Platform::cancelPending() {
    if (requestTree.isEmpty()) {
        cout << "No requests yet\n";
        return;
    }
    int id = readId("Enter request ID: ");
    Request* r = requestTree.find(id);
    if (r == NULL) {
        cout << "Request not found\n";
        return;
    }
    if (r->completed) {
        cout << "Cannot cancel: request " << id << " is completed and saved in the history\n";
        return;
    }
    pendingQueue.remove(id);
    requestTree.erase(id);
    cout << "Request " << id << " cancelled and deleted\n";
}

void Platform::findRequest() {
    if (requestTree.isEmpty()) {
        cout << "No requests yet\n";
        return;
    }
    int id = readId("Enter request ID: ");
    Request* r = requestTree.find(id);
    if (r == NULL)
        cout << "Request not found\n";
    else {
        cout << "Request found: ";
        printRequest(*r);
    }
}

void Platform::listRequests() {
    if (requestTree.isEmpty()) {
        cout << "No requests yet\n";
        return;
    }
    cout << "Number of requests: " << requestTree.size() << endl;
    cout << "\n--- Inorder (sorted by ID) ---\n";
    requestTree.inorder();
    cout << "\n--- Preorder ---\n";
    requestTree.preorder();
    cout << "\n--- Postorder ---\n";
    requestTree.postorder();
}

// =====================================================
//                 pending queue (FIFO)
// =====================================================

void Platform::showPending() {
    if (pendingQueue.isEmpty()) {
        cout << "No pending requests\n";
        return;
    }
    cout << "Pending requests (oldest first):\n";
    for (int i = 0; i < pendingQueue.size(); i++) {
        cout << i + 1 << ". ";
        printRequest(*requestTree.find(pendingQueue.get(i)));
    }
}

void Platform::completeNext() {
    if (pendingQueue.isEmpty()) {
        cout << "No pending requests\n";
        return;
    }
    if (sessionHistory.isFull()) {
        cout << "Session history is full\n";
        return;
    }
    Request* r = requestTree.find(pendingQueue.getFront());
    cout << "Oldest request: ";
    printRequest(*r);

    int n = tutorList.size();
    Tutor* arr = new Tutor[n];
    tutorList.toArray(arr);
    int i = findBySubject(arr, n, r->subject, 0);
    if (i == -1) {
        cout << "No tutor available for " << r->subject << endl;
        delete[] arr;
        return;
    }
    cout << "Tutors who teach " << r->subject << ":\n";
    while (i != -1) {
        printTutor(arr[i]);
        i = findBySubject(arr, n, r->subject, i + 1);
    }
    delete[] arr;

    int tutorId = readId("Enter tutor ID: ");
    Tutor* t = tutorList.find(tutorId);
    if (t == NULL) {
        cout << "Tutor not found\n";
        return;
    }
    if (t->subject != r->subject) {
        cout << "This tutor does not teach " << r->subject << endl;
        return;
    }
    pendingQueue.dequeue();
    r->completed = true;
    r->tutorId = tutorId;
    sessionHistory.push(r->id);
    cout << "Request " << r->id << " completed with tutor " << t->name << endl;
}

// =====================================================
//                session history (Stack)
// =====================================================

void Platform::showHistory() {
    if (sessionHistory.isEmpty()) {
        cout << "Session history is empty\n";
        return;
    }
    cout << "Session history (latest first):\n";
    for (int i = 0; i < sessionHistory.size(); i++) {
        cout << i + 1 << ". ";
        printRequest(*requestTree.find(sessionHistory.get(i)));
    }
}

void Platform::showLatestSession() {
    if (sessionHistory.isEmpty()) {
        cout << "Session history is empty\n";
        return;
    }
    cout << "Latest completed session: ";
    printRequest(*requestTree.find(sessionHistory.peek()));
}

void Platform::undoLastSession() {
    if (sessionHistory.isEmpty()) {
        cout << "Nothing to undo\n";
        return;
    }
    if (pendingQueue.isFull()) {
        cout << "Cannot undo: pending queue is full\n";
        return;
    }
    int id = sessionHistory.pop();
    Request* r = requestTree.find(id);
    r->completed = false;
    r->tutorId = 0;
    pendingQueue.enqueue(id);
    cout << "Undo: request " << id << " is pending again (added to the end of the queue)\n";
}

// =====================================================
//                 searching and sorting
// =====================================================

void Platform::tutorsBySubject() {
    if (tutorList.isEmpty()) {
        cout << "No tutors yet\n";
        return;
    }
    string subject = readLine("Enter subject: ");
    int n = tutorList.size();
    Tutor* arr = new Tutor[n];
    tutorList.toArray(arr);

    int i = findBySubject(arr, n, subject, 0);
    if (i == -1)
        cout << "No tutors for this subject\n";
    else
        cout << "Tutors who teach " << subject << " (Linear Search):\n";
    while (i != -1) {
        printTutor(arr[i]);
        i = findBySubject(arr, n, subject, i + 1);
    }
    delete[] arr;
}

void Platform::sortTutors() {
    int n = tutorList.size();
    if (n == 0) {
        cout << "No tutors yet\n";
        return;
    }
    Tutor* arr = new Tutor[n];
    tutorList.toArray(arr);
    insertionSortByName(arr, n);

    cout << "Tutors sorted by name (Insertion Sort):\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". ";
        printTutor(arr[i]);
    }
    delete[] arr;
}

void Platform::searchTutorByName() {
    int n = tutorList.size();
    if (n == 0) {
        cout << "No tutors yet\n";
        return;
    }
    string name = readLine("Enter tutor name: ");
    Tutor* arr = new Tutor[n];
    tutorList.toArray(arr);
    insertionSortByName(arr, n);
    int index = binarySearchByName(arr, n, name);

    if (index == -1)
        cout << "No tutor with this name\n";
    else {
        cout << "Tutor found (Binary Search): ";
        printTutor(arr[index]);
    }
    delete[] arr;
}

void Platform::showCounts() {
    cout << "========== Counts ==========\n";
    cout << "Tutors (Linked List): " << tutorList.size() << endl;
    cout << "Requests (BST): " << requestTree.size() << endl;
    cout << "Pending requests (Queue): " << pendingQueue.size() << endl;
    cout << "Completed sessions (Stack): " << sessionHistory.size() << endl;
}

// =====================================================
//                       menu
// =====================================================

void Platform::menu() {
    int choice;
    do {
        cout << "\n========== Peer Tutoring Platform ==========\n";
        cout << "--- Tutors ---\n";
        cout << "1. Add tutor\n";
        cout << "2. Update tutor\n";
        cout << "3. Delete tutor\n";
        cout << "4. Display tutors\n";
        cout << "--- Requests ---\n";
        cout << "5. Add request\n";
        cout << "6. Update request\n";
        cout << "7. Cancel pending request\n";
        cout << "8. Find request by ID\n";
        cout << "9. Display requests (Inorder/Preorder/Postorder)\n";
        cout << "--- Pending Queue ---\n";
        cout << "10. Display pending queue\n";
        cout << "11. Complete oldest request\n";
        cout << "--- Session History ---\n";
        cout << "12. Display session history\n";
        cout << "13. Show latest completed session\n";
        cout << "14. Undo last completed session\n";
        cout << "--- Search and Sort ---\n";
        cout << "15. Find tutors by subject\n";
        cout << "16. Sort tutors by name\n";
        cout << "17. Search tutor by name\n";
        cout << "18. Counts\n";
        cout << "19. Exit\n";
        choice = readNumber("Enter your choice: ");
        cout << endl;

        switch (choice) {
        case 1:
            addTutor();
            break;
        case 2:
            updateTutor();
            break;
        case 3:
            removeTutor();
            break;
        case 4:
            tutorList.display();
            break;
        case 5:
            addRequest();
            break;
        case 6:
            updateRequest();
            break;
        case 7:
            cancelPending();
            break;
        case 8:
            findRequest();
            break;
        case 9:
            listRequests();
            break;
        case 10:
            showPending();
            break;
        case 11:
            completeNext();
            break;
        case 12:
            showHistory();
            break;
        case 13:
            showLatestSession();
            break;
        case 14:
            undoLastSession();
            break;
        case 15:
            tutorsBySubject();
            break;
        case 16:
            sortTutors();
            break;
        case 17:
            searchTutorByName();
            break;
        case 18:
            showCounts();
            break;
        case 19:
            cout << "Goodbye\n";
            break;
        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 19);
}
