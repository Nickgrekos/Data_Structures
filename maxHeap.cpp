// Created by George Albanidis on 16/5/24.

#include "maxHeap.h"
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <algorithm>

// Default constructor initializes an empty heap
MaxHeap::MaxHeap() : heap(nullptr), capacity(0), size(0) {}

// Constructor that initializes the heap from a file
MaxHeap::MaxHeap(const std::string& filename) : heap(nullptr), capacity(0), size(0) {
    readFromFile(filename);
    buildHeap();
}

// Constructor that initializes the heap from an array
MaxHeap::MaxHeap(int* array, int arraySize) : capacity(arraySize), size(arraySize) {
    heap = new int[capacity];
    std::copy(array, array + arraySize, heap);
    buildHeap();
}

// Destructor frees the memory allocated for the heap
MaxHeap::~MaxHeap() {
    delete[] heap;
}

// Public method to insert a key into the heap
void MaxHeap::insert(int key) {
    if (size == capacity) {
        resize();
    }
    heap[size] = key;
    size++;
    heapifyUp(size - 1);
}

// Public method to extract the maximum key from the heap
int MaxHeap::extractMax() {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    int maxVal = heap[0];
    heap[0] = heap[size - 1];
    size--;
    heapifyDown(0);
    return maxVal;
}

// Public method to get the maximum key without removing it
int MaxHeap::getMax() const {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    return heap[0];
}

// Public method to check if the heap is empty
bool MaxHeap::isEmpty() const {
    return size == 0;
}

// Public method to print the elements of the heap
void MaxHeap::printHeap() const {
    for (int i = 0; i < size; ++i) {
        std::cout << heap[i] << " ";
    }
    std::cout << std::endl;
}

// Private method to maintain the heap property by moving an element up
void MaxHeap::heapifyUp(int index) {
    while (index > 0 && heap[index] > heap[(index - 1) / 2]) {
        std::swap(heap[index], heap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

// Private method to maintain the heap property by moving an element down
void MaxHeap::heapifyDown(int index) {
    int largest = index;
    int leftChild = 2 * index + 1;
    int rightChild = 2 * index + 2;

    if (leftChild < size && heap[leftChild] > heap[largest]) {
        largest = leftChild;
    }
    if (rightChild < size && heap[rightChild] > heap[largest]) {
        largest = rightChild;
    }
    if (largest != index) {
        std::swap(heap[index], heap[largest]);
        heapifyDown(largest);
    }
}

// Private method to build the heap from an unordered array
void MaxHeap::buildHeap() {
    for (int i = size / 2 - 1; i >= 0; --i) {
        heapifyDown(i);
    }
}

// Private method to read elements from a file and insert them into the heap
void MaxHeap::readFromFile(const std::string& filename) {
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
void MaxHeap::resize() {
    int newCapacity = capacity == 0 ? 1 : 2 * capacity;
    int* newHeap = new int[newCapacity];
    std::copy(heap, heap + size, newHeap);
    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

// Public method to get the current size of the heap
int MaxHeap::getSize() const {
    return size;
}