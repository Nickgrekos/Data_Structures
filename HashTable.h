//
// Created by George Albanidis on 16/5/24.
//
//Nikiforos Grekos
#ifndef DOMES_2024_HASHTABLE_H
#define DOMES_2024_HASHTABLE_H
#include <string>

using namespace std;
class HashTable{
private:
    int capacity;
    int size;
    int* array;
    bool* valid;

    //hash funtion
    int hashFunction(int num, int cap);
    //expands the getSize of the hash table
    void resize();
public:
    //Constructor
    HashTable();

    // getter επιστρεφει το πληθος των αντικειμενων
    int getSize() const;

    //Search function returns "SUCCESS" or "FAILURE"
    string search(int num);

    //insert function
    void insert(int num);
};


#endif //DOMES_2024_HASHTABLE_H
