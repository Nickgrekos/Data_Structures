//
// Created by George Albanidis on 16/5/24.
//

#ifndef DOMES_2024_MINIHEAP_H
#define DOMES_2024_MINIHEAP_H

#include <string>

class MinHeap {
public:
    MinHeap();
    MinHeap(const std::string& filename);
    MinHeap(int* array, int size);

    ~MinHeap();

    void insert(int key);
    int extractMin();
    int getMin() const;
    bool isEmpty() const;
    void printHeap() const;

private:
    int* heap;
    int capacity;
    int size;
public:
    int getSize() const;

private:

    void heapifyUp(int index);
    void heapifyDown(int index);
    void buildHeap();
    void readFromFile(const std::string& filename);
    void resize();
};

#endif //DOMES_2024_MINIHEAP_H
