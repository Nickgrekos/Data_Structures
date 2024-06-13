//
// Created by George Albanidis on 16/5/24.
//
//Nikiforos Grekos
#include <iostream>
#include <limits>
#include "graph.h"

void graph::dfs(int node, bool *visited) {
    visited[node] = true;
    for (int i = 0; i < numOfVer; ++i) {
        if (arr[node][i]!=0 && !visited[i]) {
            dfs(i, visited);
        }
    }
}

//suporting funtion for debuging
void graph::printGraphArray() {
    for(int i=0; i<numOfVer; i++) {
        for( int j=0; j<numOfVer; j++) {
            cout << arr[i][j]<< " ";
        }
        cout<< endl;
    }
}

graph::graph() {
    numOfVer = 0;
    numOfEdg = 0;
}

graph::~graph() {
    for (int i = 0; i < numOfVer; ++i) {
        delete[] arr[i];
    }
    delete[] arr;
    delete[] ver;
}

int graph::getNumOfVer() const {
    return numOfVer;
}

int graph::getNumOfEdg() const {
    return numOfEdg;
}

int graph::addVer(int v) {
    //checks if it is the fist vertex
    if (numOfVer==0) {
        ver = new int[1];
        ver[0] = v;

        arr = new int*[1];
        arr[0] = new int[1];

        arr[0][0] = 0;
    }
    else {
        // Allocate new memory for vertices and adjacency matrix
        int* newVer = new int[numOfVer + 1];
        int** newArr = new int*[numOfVer + 1];

        // Copy existing vertices
        for (int i = 0; i < numOfVer; i++) {
            newVer[i] = ver[i];
        }
        newVer[numOfVer] = v;

        // Allocate memory for each row in newArr and initialize it with 0
        for (int i = 0; i <= numOfVer; i++) {
            newArr[i] = new int[numOfVer + 1];
            for (int j = 0; j <= numOfVer; j++) {
                newArr[i][j] = 0;
            }
        }

        // Copy existing adjacency matrix elements
        for (int i = 0; i < numOfVer; i++) {
            for (int j = 0; j < numOfVer; j++) {
                newArr[i][j] = arr[i][j];
            }
        }

        // Delete old memory
        delete[] ver;
        for (int i = 0; i < numOfVer; i++) {
            delete[] arr[i];
        }
        delete[] arr;

        // Update ver and arr to point to the new arrays
        ver = newVer;
        arr = newArr;
    }
    numOfVer++;
    return numOfVer-1;
}

int graph::computeShortestPath(int num1, int num2) {
    // check if the verices exist and finds there places in the array
    int num1indx = -1;
    int num2indx = -1;
    int i=0;
    while (i<numOfVer && (num1indx == -1 || num2indx == -1)){
        if (ver[i]==num1)
            num1indx = i;
        if (ver[i]==num2)
            num2indx = i;
        i++;
    }
    //if one or both of the vertices don't exist returns -1
    if (num1indx == -1 || num2indx == -1)
        return -1;

    //dijkstra's algorith

    // array that keeps track of witch vertices have been viseted
    bool* visited =  new bool[numOfVer];
    for (i=0; i<numOfVer; i++)
        visited[i] = false;

    //array that keeps track of the shortest distance from "num1"
    int* minDist = new int[numOfVer];
    for (i=0; i<numOfVer; i++) {
        if (i == num1indx) {
            minDist[i] = 0;
        }
        else
            minDist[i] = std::numeric_limits<int>::max();  // the maximum value of int
    }

    int position = num1indx;
    int dist;
    //bool veriable that stops the argorithm when the current vertex has no unviseted neighbours
    bool stop;
    do {
        dist = minDist[position];
        visited[position] = true;
        //examine unvisited neighbours and update the minimum distance if needed
        stop = false;
        for (int j=0; j<numOfVer; j++) {
            if (!visited[j]) {
                if (arr[position][j]!=0 && dist + arr[position][j] < minDist[j]){
                    stop = true;
                    minDist[j] = dist + arr[position][j];
                }
            }
        }
        //find and go to the unvisited vertex with the smallest known distance
        int min = std::numeric_limits<int>::max();  // the maximum value of int
        for (i=0; i<numOfVer; i++) {
            if (!visited[i]) {
                if (minDist[i]< min) {
                    min = minDist[i];
                    position = i;
                }
            }
        }
    }while(stop);
    delete[] visited;
    //returns the minimum distance from "num1" to "mun2" if there is no path betwin them returns -1
    if (minDist[num2indx]== std::numeric_limits<int>::max()) {
        delete[] minDist;
        return -1;
    }

    int r = minDist[num2indx];
    delete[] minDist;
    return r;

}


//missing funtion for the computeSpanningTree() funtion to work
bool createsCycle() {
}

//supoting funtion for quick short
void swap(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}
//supoting funtion for quick short
void swapPairs(int* a, int* b) {
    swap(a[0], b[0]);
    swap(a[1], b[1]);
}
//supoting funtion for quick short
int partition(int* minEdge, int** verIndx, int low, int high) {
    int pivot = minEdge[high]; // pivot
    int i = (low - 1); // Index of smaller element

    for (int j = low; j <= high - 1; j++) {
        if (minEdge[j] <= pivot) {
            i++; // increment index of smaller element
            swap(minEdge[i], minEdge[j]);
            swapPairs(verIndx[i], verIndx[j]);
        }
    }
    swap(minEdge[i + 1], minEdge[high]);
    swapPairs(verIndx[i + 1], verIndx[high]);
    return (i + 1);
}
//quick sort funtion for computeSpanningTree() funtion
void quickSort(int* minEdge, int** verIndx, int low, int high) {
    if (low < high) {
        int pi = partition(minEdge, verIndx, low, high);

        // Recursively sort elements before
        // partition and after partition
        quickSort(minEdge, verIndx, low, pi - 1);
        quickSort(minEdge, verIndx, pi + 1, high);
    }
}

int graph::computeSpanningTree() {
    int i,j,n;

    //array that shorts all the edges in the graph form the smallest to largerst
    int *minEdge;
    minEdge = new int[numOfEdg];

    //array parallel to minEdge array that stores the two vertices that the edge is connecting
    int **verIndx;
    verIndx = new int*[numOfEdg];
    for (i=0; i<numOfEdg; i++)
        verIndx[i] = new int[2];

    //finds all the existing vertices form the matrix arr puts them in the minEdge array allong with there connected vertices
    n =0;
    for(i=0; i<numOfVer; i++) {
        for(j=i+1; j<numOfVer; j++) {
            if (arr[i][j] != 0) {
                minEdge[n] = arr[i][j];
                verIndx[n][0] = i;
                verIndx[n][1] = j;
                n++;
            }
        }
    }

    //runs a quick short in the minEdge array
    quickSort(minEdge, verIndx, 0, numOfEdg - 1);

    //print (to be deleted)
    std::cout << "Sorted edges by weight: " << std::endl;
    for (i = 0; i < numOfEdg; i++){
        std::cout << "Edge: " << verIndx[i][0] << "-" << verIndx[i][1] << " Weight: " << minEdge[i] << std::endl;
    }

    bool *connected;
    connected = new bool[numOfEdg];
    for (i=0; i<numOfEdg; i++)
        connected[i] = false;



    //run kruskal's algorithm
    i=0;
    int numOfConnectedEdges = 0;
    int sum = 0;
    //the smallest spanning tree always has n-1 edges (n= number of vertices)
    /*
    while (numOfConnectedEdges < numOfVer-1) {
        //funtion that returns true if by adding the i edge creates a cycle

        if(!createsCycle(minEdge, verIndx, connected, i)){
            sum += minEdge[i];
            connected[i] = true;
            numOfConnectedEdges++;
        }
        i++;
    }
    */

    // Free allocated memory
    delete[] connected;
    delete[] minEdge;
    for (i = 0; i < numOfEdg; i++) {
        delete[] verIndx[i];
    }
    delete[] verIndx;

    // return sum;
    return 0;
}

int graph::findConnectedComponents() {
    int i;
    //array that keeps track of witch vertices have been visited
    bool* visited =  new bool[numOfVer];
    for (i=0; i<numOfVer; i++)
        visited[i] = false;
    int count = 0;

    //find the number of connected components
    for (int i = 0; i < numOfVer; ++i) {
        if (!visited[i]) {
            dfs(i, visited);
            ++count;
        }
    }
    //free alocated memory
    delete[] visited;

    return count;
}

void graph::insert(int num1, int num2, int weight){
    // check if the verices exist and finds there places in the array
    int num1indx = -1;
    int num2indx = -1;
    int i=0;

    while (i<numOfVer && (num1indx == -1 || num2indx == -1)) {
        if (ver[i]==num1)
                num1indx = i;
        if (ver[i]==num2)
                num2indx = i;
        i++;
    }

    // iputs the vertices if they don't exist
    if (num1indx == -1)
        num1indx = addVer(num1);

    if (num2indx == -1)
        num2indx = addVer(num2);

    //inputs the edge and it's weight if it does't exist allready
    if (arr[num1indx][num2indx] == 0) {
        arr[num1indx][num2indx] = weight;
        arr[num2indx][num1indx] = weight;
        numOfEdg++;
    }
}

void graph::deleteEdge(int num1, int num2) {
    // check if the verices exist and finds there places in the array
    int num1indx = -1;
    int num2indx = -1;
    int i=0;
    while (i<numOfVer && num1indx == -1 && num2indx == -1) {
        if (ver[i]==num1)
            num1indx = i;
        if (ver[i]==num2)
            num2indx = i;
    }
    //if both vertices exist deletes the edge betwin them
    if (num1indx != -1 && num2indx != -1) {
        arr[num1indx][num2indx] = 0;
        arr[num2indx][num1indx] = 0;
    }
}
