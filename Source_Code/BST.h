#ifndef BST_H
#define BST_H

#include "Models.h"

struct RequestNode {
    Request data;
    RequestNode* left;
    RequestNode* right;
};

class BinarySearchTree {
private:
    RequestNode* root;
    int count;

    RequestNode* insertNode(RequestNode* node, Request r);
    RequestNode* findNode(RequestNode* node, int id);
    RequestNode* minNode(RequestNode* node);
    RequestNode* eraseNode(RequestNode* node, int id);
    void inorder(RequestNode* node);
    void preorder(RequestNode* node);
    void postorder(RequestNode* node);
    bool usesTutor(RequestNode* node, int tutorId);
    void clear(RequestNode* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();
    bool isEmpty();
    int size();
    bool insert(Request r);
    Request* find(int id);
    bool erase(int id);
    void inorder();
    void preorder();
    void postorder();
    bool usesTutor(int tutorId);
};

void printRequest(Request r);

#endif
