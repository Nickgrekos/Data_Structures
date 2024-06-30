// Created by George Albanidis on 16/5/24.

#include "miniHeap.h"
#include <iostream>
#include <fstream>

// Default constructor initializes an empty heap
MinHeap::MinHeap() : heap(nullptr), capacity(0), size(0) {}

// Constructor that initializes the heap from a file
MinHeap::MinHeap(const std::string& filename) : heap(nullptr), capacity(0), size(0) {
    readFromFile(filename);
    buildHeap();
}

// Constructor that initializes the heap from an array
MinHeap::MinHeap(int* array, int arraySize) : capacity(arraySize), size(arraySize) {
    heap = new int[capacity];
    std::copy(array, array + arraySize, heap);
    buildHeap();
}

// Destructor frees the memory allocated for the heap
MinHeap::~MinHeap() {
    delete[] heap;
}

// Public method to insert a key into the heap
void MinHeap::insert(int key) {
    if (size == capacity) {
        resize();
    }
    heap[size] = key;
    size++;
    heapifyUp(size - 1);
}

// Public method to extract the minimum key from the heap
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

// Public method to get the minimum key without removing it
int MinHeap::getMin() const {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    return heap[0];
}

// Public method to check if the heap is empty
bool MinHeap::isEmpty() const {
    return size == 0;
}

// Public method to print the elements of the heap
void MinHeap::printHeap() const {
    for (int i = 0; i < size; ++i) {
        std::cout << heap[i] << " ";
    }
    std::cout << std::endl;
}

// Private method to maintain the heap property by moving an element up
void MinHeap::heapifyUp(int index) {
    while (index > 0 && heap[index] < heap[(index - 1) / 2]) {
        std::swap(heap[index], heap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

// Private method to maintain the heap property by moving an element down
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

// Private method to build the heap from an unordered array
void MinHeap::buildHeap() {
    for (int i = size / 2 - 1; i >= 0; --i) {
        heapifyDown(i);
    }
}

// Private method to read elements from a file and insert them into the heap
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

// Private method to resize the heap's capacity when it is full
void MinHeap::resize() {
    int newCapacity = capacity == 0 ? 1 : 2 * capacity;
    int* newHeap = new int[newCapacity];
    std::copy(heap, heap + size, newHeap);
    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

// Public method to get the current size of the heap
int MinHeap::getSize() const {
    return size;
}