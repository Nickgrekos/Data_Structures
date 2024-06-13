//
// Created by George Albanidis on 16/5/24.
//
//nick
#include <iostream>
#include <string>
#include <graph.h>
using namespace std;
#include "hashTable.h"


int main() {

    graph g;
    g.insert(1,2,6);

    g.insert(2,3,5);

    g.insert(1,4,1);

    g.insert(4,2,2);

    g.insert(4,5,1);

    g.insert(2,5,2);

    g.insert(5,3,5);

    g.printGraphArray();
    cout<<"shortest path: "<<g.computeShortestPath(1,5);

    //g.computeSpanningTree();

    cout<<"num of connected components:" << g.findConnectedComponents();

    return 0;
}
