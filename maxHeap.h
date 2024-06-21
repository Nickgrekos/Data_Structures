//
// Created by George Albanidis on 16/5/24.
//

#ifndef DOMES_2024_MAXHEAP_H
#define DOMES_2024_MAXHEAP_H



#include <string>

class MaxHeap {
public:
    MaxHeap();
    MaxHeap(const std::string& filename);
    MaxHeap(int* array, int size);

    ~MaxHeap();

    void insert(int key);
    int extractMax();
    int getMax() const;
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



#endif //DOMES_2024_MAXHEAP_H
