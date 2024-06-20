//
// Created by George Albanidis on 16/5/24.
//

//nick
//Nikiforos Grekos
#include "HashTable.h"
#include <string>
using namespace std;

HashTable::HashTable() {
    int i;
    size = 0;
    //subject to be changed
    capacity = 100;
    array = new int[capacity];
    valid = new bool[capacity];
    for (i = 0; i < capacity; i++) {
        valid[i] = false;
    }
}

int HashTable::getSize() const {
    return size;
}

int HashTable::hashFunction(int num, int cap){
        const unsigned int primeMultiplier = 2654435761u;
        return ( num * primeMultiplier) % cap;
}

void HashTable::resize() {
    int newCapacity = capacity * 2;
    int* newArray = new int[newCapacity];
    bool* newValid = new bool[newCapacity];

    for (int i = 0; i < newCapacity; i++) {
        newValid[i] = false;
    }

    for (int i = 0; i < capacity; i++) {
        if (valid[i]) {
            int num = array[i];
            int h = hashFunction(num, newCapacity);
            while (newValid[h]) {
                h = (h + 1) % newCapacity;
            }
            newArray[h] = num;
            newValid[h] = true;
        }
    }

    delete[] array;
    delete[] valid;

    array = newArray;
    valid = newValid;
    capacity = newCapacity;
}

//returns "SUCCESS" or "FAILURE"
string HashTable::search(int num){
        int h = hashFunction(num, capacity);

        if (!valid[h])
            return "FAILURE";
        if (valid[h] && array[h] == num)
            return "SUCCESS";
        if (valid[h] && array[h] != num) {
            int ogH = h;
            do {
                h = (h + 1) % capacity;
            } while (valid[h] && array[h] != num && h != ogH);
            if (h == ogH || !valid[h])
                return "FAILURE";
            else
                return "SUCCESS";
        }
        return "something went really wrong";
    }
void HashTable::insert(int num) {
        if (size >= capacity * 0.7) {
            resize();
        }

        int h = hashFunction(num, capacity);
        while (valid[h]) {
            h = (h + 1) % capacity;
        }
        array[h] = num;
        valid[h] = true;
        size++;
    }



