#include "Algorithms.h"

// ---------- Linear Search ----------
int findBySubject(Tutor arr[], int n, string subject, int start) {
    for (int i = start; i < n; i++) {
        if (arr[i].subject == subject)
            return i;
    }
    return -1;
}

// ---------- Insertion Sort ----------
void insertionSortByName(Tutor arr[], int n) {
    for (int i = 1; i < n; i++) {
        Tutor key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].name > key.name) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// ---------- Binary Search ----------
int binarySearchByName(Tutor arr[], int n, string name) {
    int low = 0;
    int high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid].name == name)
            return mid;
        if (arr[mid].name < name)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}
