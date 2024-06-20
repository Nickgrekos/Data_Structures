//
// Created by George Albanidis on 16/5/24.
//

#include "miniHeap.h"
#include <iostream>
#include <fstream>

MinHeap::MinHeap() : heap(nullptr), capacity(0), size(0) {}

MinHeap::MinHeap(const std::string& filename) : heap(nullptr), capacity(0), size(0) {
    readFromFile(filename);
    buildHeap();
}

MinHeap::MinHeap(int* array, int arraySize) : capacity(arraySize), size(arraySize) {
    heap = new int[capacity];
    std::copy(array, array + arraySize, heap);
    buildHeap();
}

MinHeap::~MinHeap() {
    delete[] heap;
}

void MinHeap::insert(int key) {
    if (size == capacity) {
        resize();
    }
    heap[size] = key;
    size++;
    heapifyUp(size - 1);
}

int MinHeap::extractMin() {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    int minVal = heap[0];
    heap[0] = heap[size - 1];
    size--;
    heapifyDown(0);
    return minVal;
}

int MinHeap::getMin() const {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    return heap[0];
}

bool MinHeap::isEmpty() const {
    return size == 0;
}

void MinHeap::printHeap() const {
    for (int i = 0; i < size; ++i) {
        std::cout << heap[i] << " ";
    }
    std::cout << std::endl;
}

void MinHeap::heapifyUp(int index) {
    while (index > 0 && heap[index] < heap[(index - 1) / 2]) {
        std::swap(heap[index], heap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

void MinHeap::heapifyDown(int index) {
    int smallest = index;
    int leftChild = 2 * index + 1;
    int rightChild = 2 * index + 2;

    if (leftChild < size && heap[leftChild] < heap[smallest]) {
        smallest = leftChild;
    }
    if (rightChild < size && heap[rightChild] < heap[smallest]) {
        smallest = rightChild;
    }
    if (smallest != index) {
        std::swap(heap[index], heap[smallest]);
        heapifyDown(smallest);
    }
}

void MinHeap::buildHeap() {
    for (int i = size / 2 - 1; i >= 0; --i) {
        heapifyDown(i);
    }
}

void MinHeap::readFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file");
    }

    int number;
    while (file >> number) {
        insert(number);
    }
    file.close();
}

void MinHeap::resize() {
    int newCapacity = capacity == 0 ? 1 : 2 * capacity;
    int* newHeap = new int[newCapacity];
    std::copy(heap, heap + size, newHeap);
    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

int MinHeap::getSize() const {
    return size;
}
