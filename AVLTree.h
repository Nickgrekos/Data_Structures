//
// Created by George Albanidis on 16/5/24.
//

#ifndef DOMES_2024_AVLTREE_H
#define DOMES_2024_AVLTREE_H

#include <iostream>

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
public:
    AVLTree();
    ~AVLTree();

    void insert(int key);
    void remove(int key);
    bool find(int key) const;
    void printTree() const;
    int size() const;
    int findMin() const; // New method to find the minimum key

private:
    Node* root;
    int nodeCount;

    Node* insert(Node* node, int key);
    Node* remove(Node* node, int key);
    Node* findMinNode(Node* node) const; // Helper method to find the minimum node
    Node* removeMin(Node* node);
    Node* rotateLeft(Node* node);
    Node* rotateRight(Node* node);
    Node* balance(Node* node);
    int height(Node* node) const;
    int balanceFactor(Node* node) const;
    void updateHeight(Node* node);
    void printTree(Node* node, int indent) const;
    void destroyTree(Node* node);
};


#endif //DOMES_2024_AVLTREE_H
