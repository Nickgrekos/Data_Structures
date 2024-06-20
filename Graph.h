//
// Created by George Albanidis on 16/5/24.
//
// Nikiforos Grekos

#ifndef DOMES_2024_GRAPH_H
#define DOMES_2024_GRAPH_H
#include <string>
using namespace std;

class Graph {
private:
    int numOfVer;
    int numOfEdg;
    //array of vert
    int *ver;
    //matrix representing the edges between vertices
    int **arr;
    //runs dfs algorith
    void dfs(int node, bool* visited);
public:
    void printGraphArray();
    //constructor
    Graph();
    //decostructor
    ~Graph();

    //getter for number of vertices
    int getNumOfVer() const;
    //getter for number of edges
    int getNumOfEdg() const;

    //adds a vertice if it doesn't exist allready and returns its index
    int addVer(int v);  

    //computes and returns the cost of the smallest route from vertices "num1" to "num2" if no routes exist returns -1 (using dijkstra's algorithm)
    int computeShortestPath(int num1, int num2);

    //returns the total weight of the smallest spanning tree of the Graph (using prim's algorithm)
    int computeSpanningTree();

    //returns the number of conected components of the Graph (using dfs)
    int findConnectedComponents();

    //insets an edge if it doesn't exists (it will also isert any new vertices)
    void insert(int num1, int num2, int weight);

    // deletes an edge betwin vertices num1 and num2
    void deleteEdge(int num1, int num2);
};


#endif //DOMES_2024_GRAPH_H
