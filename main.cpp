//
// Created by George Albanidis on 16/5/24.
//
//nick
#include <iostream>
#include <string>
#include <graph.h>
#include <maxHeap.h>
#include <AVLTree.h>
#include <miniHeap.h>
using namespace std;
#include "hashTable.h"


int main() {
    MinHeap m;
    cout<<m.isEmpty()<<endl;
   m.insert(3                                                                                                                                        );
   m.insert(10);
   m.insert(1);
   m.printHeap();
    cout<<m.getMin()<<endl;
   cout<<m.extractMin()<<endl;
   m.printHeap();
    cout<<m.isEmpty()<<endl;
    return 0;
}
