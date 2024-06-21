//
// Created by George Albanidis on 16/5/24.
//

#include "maxHeap.h"

#include "MaxHeap.h"
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <algorithm>

MaxHeap::MaxHeap() : heap(nullptr), capacity(0), size(0) {}

MaxHeap::MaxHeap(const std::string& filename) : heap(nullptr), capacity(0), size(0) {
    readFromFile(filename);
    buildHeap();
}

MaxHeap::MaxHeap(int* array, int arraySize) : capacity(arraySize), size(arraySize) {
    heap = new int[capacity];
    std::copy(array, array + arraySize, heap);
    buildHeap();
}

MaxHeap::~MaxHeap() {
    delete[] heap;
}

void MaxHeap::insert(int key) {
    if (size == capacity) {
        resize();
    }
    heap[size] = key;
    size++;
    heapifyUp(size - 1);
}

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

int MaxHeap::getMax() const {
    if (isEmpty()) {
        throw std::runtime_error("Heap is empty");
    }
    return heap[0];
}

bool MaxHeap::isEmpty() const {
    return size == 0;
}

void MaxHeap::printHeap() const {
    for (int i = 0; i < size; ++i) {
        std::cout << heap[i] << " ";
    }
    std::cout << std::endl;
}

void MaxHeap::heapifyUp(int index) {
    while (index > 0 && heap[index] > heap[(index - 1) / 2]) {
        std::swap(heap[index], heap[(index - 1) / 2]);
        index = (index - 1) / 2;
    }
}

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

void MaxHeap::buildHeap() {
    for (int i = size / 2 - 1; i >= 0; --i) {
        heapifyDown(i);
    }
}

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

void MaxHeap::resize() {
    int newCapacity = capacity == 0 ? 1 : 2 * capacity;
    int* newHeap = new int[newCapacity];
    std::copy(heap, heap + size, newHeap);
    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}

int MaxHeap::getSize() const {
    return size;
}
