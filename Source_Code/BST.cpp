#include "BST.h"
#include <iostream>
using namespace std;

void printRequest(Request r) {
    cout << "ID: " << r.id << " | Student: " << r.student << " | Subject: " << r.subject;
    if (r.completed)
        cout << " | Status: Completed | Tutor: " << r.tutorId << endl;
    else
        cout << " | Status: Pending" << endl;
}

BinarySearchTree::BinarySearchTree() {
    root = NULL;
    count = 0;
}

BinarySearchTree::~BinarySearchTree() {
    clear(root);
}

void BinarySearchTree::clear(RequestNode* node) {
    if (node == NULL)
        return;
    clear(node->left);
    clear(node->right);
    delete node;
}

bool BinarySearchTree::isEmpty() {
    return root == NULL;
}

int BinarySearchTree::size() {
    return count;
}

// ---------- insert ----------
RequestNode* BinarySearchTree::insertNode(RequestNode* node, Request r) {
    if (node == NULL) {
        RequestNode* newNode = new RequestNode;
        newNode->data = r;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }
    if (r.id < node->data.id)
        node->left = insertNode(node->left, r);
    else
        node->right = insertNode(node->right, r);
    return node;
}

bool BinarySearchTree::insert(Request r) {
    if (find(r.id) != NULL)
        return false;
    root = insertNode(root, r);
    count++;
    return true;
}

// ---------- find ----------
RequestNode* BinarySearchTree::findNode(RequestNode* node, int id) {
    if (node == NULL || node->data.id == id)
        return node;
    if (id < node->data.id)
        return findNode(node->left, id);
    return findNode(node->right, id);
}

Request* BinarySearchTree::find(int id) {
    RequestNode* node = findNode(root, id);
    if (node == NULL)
        return NULL;
    return &node->data;
}

// ---------- erase ----------
RequestNode* BinarySearchTree::minNode(RequestNode* node) {
    while (node->left != NULL)
        node = node->left;
    return node;
}

RequestNode* BinarySearchTree::eraseNode(RequestNode* node, int id) {
    if (node == NULL)
        return NULL;

    if (id < node->data.id)
        node->left = eraseNode(node->left, id);
    else if (id > node->data.id)
        node->right = eraseNode(node->right, id);
    else {
        if (node->left == NULL) {
            RequestNode* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == NULL) {
            RequestNode* temp = node->left;
            delete node;
            return temp;
        }
        RequestNode* successor = minNode(node->right);
        node->data = successor->data;
        node->right = eraseNode(node->right, successor->data.id);
    }
    return node;
}

bool BinarySearchTree::erase(int id) {
    if (find(id) == NULL)
        return false;
    root = eraseNode(root, id);
    count--;
    return true;
}

// ---------- traversals ----------
void BinarySearchTree::inorder(RequestNode* node) {
    if (node == NULL)
        return;
    inorder(node->left);
    printRequest(node->data);
    inorder(node->right);
}

void BinarySearchTree::preorder(RequestNode* node) {
    if (node == NULL)
        return;
    printRequest(node->data);
    preorder(node->left);
    preorder(node->right);
}

void BinarySearchTree::postorder(RequestNode* node) {
    if (node == NULL)
        return;
    postorder(node->left);
    postorder(node->right);
    printRequest(node->data);
}

void BinarySearchTree::inorder() {
    inorder(root);
}

void BinarySearchTree::preorder() {
    preorder(root);
}

void BinarySearchTree::postorder() {
    postorder(root);
}

// ---------- usesTutor ----------
bool BinarySearchTree::usesTutor(RequestNode* node, int tutorId) {
    if (node == NULL)
        return false;
    if (node->data.completed && node->data.tutorId == tutorId)
        return true;
    return usesTutor(node->left, tutorId) || usesTutor(node->right, tutorId);
}

bool BinarySearchTree::usesTutor(int tutorId) {
    return usesTutor(root, tutorId);
}
