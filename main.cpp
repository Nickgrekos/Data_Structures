 //
// Created by George Albanidis on 16/5/24.
// co-writer Nikiforos Grekos
//
#include <iostream>
#include <string>
#include <Graph.h>
#include <maxHeap.h>
#include <AVLTree.h>
#include <miniHeap.h>
#include <fstream>
#include <sstream>
#include <chrono>
#include "HashTable.h"
using namespace std;

/*
 *μεταβλητη τυπου string που περιεχει το ονομα του αρχειου "commands.txt" αν το προγραμμα αδυνατει να
 *ανοιξει το αρχειο, η μεταβλητή commads μπορει να αλλαξει στο abloslute path του αρχειου
*/
const string commandsFname = "commands.txt";

const string outputFname = "output.txt";

//φτιαχνει ενα στρινγ πο τα περιεχομεαν ενος φακελου για να τα χρησιμοποιησουμε στην δημιουργεια των δομων
std::string built(const std::string& filename){
    std::ifstream inputFile(filename); // Ανοίγει το αρχείο "filename.txt" για ανάγνωση

    if (!inputFile.is_open()) {
        std::cerr << filename << " Unable to open file (try changing the name of the files on commands.txt to the ablolute path)\n";
        return "Unable to open file";
    }else {
        // Εδώ μπορείς να διαβάζεις το αρχείο γραμμή προς γραμμή
        std::string line;
        std::stringstream buffer;
        while (std::getline(inputFile, line)) {
            // Εδώ μπορείς να εκτυπώνεις ή να επεξεργάζεσαι τη γραμμή όπως θες
            buffer << line << " ";
        }
        std::string final = buffer.str();
        inputFile.close(); // Κλείσιμο του αρχείου μετά το πέρας της ανάγνωσης
        if (!final.empty() && final.back() == ' ') {
            final.pop_back();
        }
        return final;
    }
}


bool contains(const std::string& mainStr, const std::string& subStr) {
    // Use the find method to check for the substring
    if (mainStr.find(subStr) != std::string::npos) {
        return true;
    } else {
        return false;
    }
}

int caseCode(const std::string& line) {
    if (contains(line, "BUILD MINHEAP"))
        return 1;
    else if (contains(line, "BUILD MAXHEAP"))
        return 2;
    else if (contains(line, "BUILD AVLTREE"))
        return 3;
    else if (contains(line, "BUILD GRAPH"))
        return 4;
    else if (contains(line, "BUILD HASHTABLE"))
        return 5;
    else if (contains(line, "GETSIZE MINHEAP"))
        return 6;
    else if (contains(line, "GETSIZE MAXHEAP"))
        return 7;
    else if (contains(line, "GETSIZE AVLTREE"))
        return 8;
    else if (contains(line, "GETSIZE GRAPH"))
        return 9;
    else if (contains(line, "GETSIZE HASHTABLE"))
        return 10;
    else if (contains(line, "FINDMIN MINHEAP"))
        return 11;
    else if (contains(line, "FINDMAX MAXHEAP"))
        return 12;
    else if (contains(line, "FINDMIN AVLTREE"))
        return 13;
    else if (contains(line, "SEARCH AVLTREE"))
        return 14;
    else if (contains(line, "SEARCH HASHTABLE"))
        return 15;
    else if (contains(line, "COMPUTESHORTESTPATH GRAPH"))
        return 16;
    else if (contains(line, "COMPUTESPANNINGTREE GRAPH"))
        return 17;
    else if (contains(line, "FINDCONNECTEDCOMPONENTS GRAPH"))
        return 18;
    else if (contains(line, "INSERT MAXHEAP"))
        return 19;
    else if (contains(line, "INSERT MINHEAP"))
        return 20;
    else if (contains(line, "INSERT AVLTREE"))
        return 21;
    else if (contains(line, "INSERT HASHTABLE"))
        return 22;
    else if (contains(line, "INSERT GRAPH"))
        return 23;
    else if (contains(line, "DELETEMIN MINHEAP"))
        return 24;
    else if (contains(line, "DELETEMAX MAXHEAP"))
        return 25;
    else if (contains(line, "DELETE AVLTREE"))
        return 26;
    else if (contains(line, "DELETE GRAPH"))
        return 27;
    else
        return -1;  // Return -1 if no match is found
}


int main() {
    MinHeap minHeap;
    MaxHeap maxHeap;
    AVLTree avlTree;
    Graph graph;
    HashTable hashTable;


    std::ofstream output;

    output.open(outputFname);
    if (!output){
        std::cerr<<"output file did not open (try changing outputFname to ablolute path)"<<std::endl;
        return 1;
    }
    std::ifstream inputFile(commandsFname);// Ανοίγει το αρχείο "commands.txt" για ανάγνωση αν δεν δουλευει αντικαταστησε το ονομα με το ablsolute path του αρχειου

    if (!inputFile.is_open()) {
        std::cerr << "Unable to open file (try changing commandsFname to ablolute path)\n";
        return 1;
    }

    // Εδώ μπορείς να διαβάζεις το αρχείο γραμμή προς γραμμή
    std::string line;
    while (std::getline(inputFile, line)) {
        int c ;
        c = caseCode(line);

        if (c==1){//BUILD MINHEAP
            auto start = std::chrono::high_resolution_clock::now();
            std::string input = built(line.substr(14));

            std::istringstream iss(input);
            int number;
            while (iss >> number) {
               minHeap.insert(number);
            }
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"BUILD MINHEAP Time: " << duration.count() << std::endl;

        }
        if (c==2){//BUILD MAXHEAP
            auto start = std::chrono::high_resolution_clock::now();
            std::string input = built(line.substr(14));

            std::istringstream iss(input);
            int number;
            while (iss >> number) {
                maxHeap.insert(number);
            }
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"BUILD MAXHEAP Time: " << duration.count() << std::endl;

        }
        if (c==3){//BUILD AVLTREE
            auto start = std::chrono::high_resolution_clock::now();
            std::string input = built(line.substr(14));

            std::istringstream iss(input);
            int number;
            while (iss >> number) {
                avlTree.insert(number);
            }
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"BUILD AVLTREE Time: " << duration.count() << std::endl;
        }
        if (c==4){//BUILD GRAPH
            auto start = std::chrono::high_resolution_clock::now();
            std::string input = built(line.substr(12));

            std::istringstream iss(input);

            int number, num1, num2, weight, i;
            i=1;
            while (iss >> number) {
                if (i==1) {
                    num1 = number;
                    i++;
                }
                else if (i==2) {
                    num2 = number;
                    i++;
                }
                else if (i==3) {
                    weight = number;
                    graph.insert(num1, num2, weight);
                    i=1;
                }
            }
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"BUILD GRAPH Time: " << duration.count() << std::endl;
        }
        if (c==5){//BUILD HASHTABLE
            auto start = std::chrono::high_resolution_clock::now();
            std::string input = built(line.substr(16));

            std::istringstream iss(input);
            int number;
            while (iss >> number) {
                hashTable.insert(number);
            }
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"BUILD HASHTABLE Time: " << duration.count() << std::endl;
        }
        if(c==6){//GETSIZE MINHEAP
            int size;
            auto start = std::chrono::high_resolution_clock::now();
            size = minHeap.getSize();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"GETSIZE MINHEAP getSize "<< size <<" time: "<< duration.count()<<std::endl;
        }
        if(c==7){//GETSIZE MAXHEAP
            int size;
            auto start = std::chrono::high_resolution_clock::now();
            size = maxHeap.getSize();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"GETSIZE MAXHEAP getSize "<< size <<" time: "<< duration.count()<<std::endl;
        }
        if(c==8){//GETSIZE AVLTREE
            int size;
            auto start = std::chrono::high_resolution_clock::now();
            size = avlTree.size();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"GETSIZE AVLTREE getSize "<< size <<" time: "<< duration.count()<<std::endl;
        }
        if(c==9){//GETSIZE GRAPH
            int numOfVer, numOfEdg;
            auto start = std::chrono::high_resolution_clock::now();
            numOfVer = graph.getNumOfVer();
            numOfEdg = graph.getNumOfEdg();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"GETSIZE GRAPH number of vertices: "<< numOfVer <<" number of edges: "<< numOfEdg <<" time: "<< duration.count()<<std::endl;
        }
        if(c==10){//GETSIZE HASHTABLE
            int size;
            auto start = std::chrono::high_resolution_clock::now();
            size = hashTable.getSize();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"GETSIZE HASHTABLE size: "<< size <<" time: "<< duration.count()<<std::endl;
        }

        if(c==11){//FINDMIN MINHEAP
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            num = minHeap.getMin();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"FINDMIN MINHEAP min: "<< num <<" time: "<< duration.count()<<std::endl;
        }

        if (c==12){//FINDMAX MAXHEAP
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            num = maxHeap.getMax();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"FINDMAX MAXHEAP max: "<< num <<" time: "<< duration.count()<<std::endl;
        }

        if (c==13){//FINDMIN AVLTREE
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            num = avlTree.findMin();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"FINDMIN AVLTREE min: "<< num <<" time: "<< duration.count()<<std::endl;
        }

        if (c==14){//SEARCH AVLTREE
            bool is;
            auto start = std::chrono::high_resolution_clock::now();
            std::string input = line.substr(15);
            int num;
            num = stoi(input);
            is = avlTree.find(num);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            if (is){
                output<<"SEARCH AVLTREE "<< num << " result: SUCCESS time: "<< duration.count()<<std::endl;
            } else{
                output<<"SEARCH AVLTREE "<< num << " result: FAILURE time: "<< duration.count()<<std::endl;
            }
        }
        if(c==15){//SEARCH HASHTABLE
            int num;
            string result;
            auto start = std::chrono::high_resolution_clock::now();
            string input = line.substr(17);
            num = stoi(input);//converting string to int
            result = hashTable.search(num);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"SEARCH HASHTABLE "<< num << " result: " << result <<" time: "<< duration.count()<<std::endl;
        }
        if(c==16){//COMPUTESHORTESTPATH GRAPH
            int num1, num2, result;
            auto start = std::chrono::high_resolution_clock::now();
            string input = line.substr(26);
            istringstream iss(input);
            iss >> num1 >> num2;
            result = graph.computeShortestPath(num1, num2);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"COMPUTESHORTESTPATH GRAPH "<< num1 <<", "<< num2 << " result: " << result <<" time: "<< duration.count()<<std::endl;
        }
        if(c==17){//COMPUTESPANNINGTREE GRAPH
            int cost;
            auto start = std::chrono::high_resolution_clock::now();
            cost = graph.computeSpanningTree();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"COMPUTESPANNINGTREE GRAPH cost: "<< cost <<" time: "<< duration.count()<<std::endl;
        }
        if(c==18){//FINDCONNECTEDCOMPONENTS GRAPH
            int numOfComp;
            auto start = std::chrono::high_resolution_clock::now();
            numOfComp = graph.findConnectedComponents();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"FINDCONNECTEDCOMPONENTS GRAPH number of components: "<< numOfComp <<" time: "<< duration.count()<<std::endl;
        }
        if (c==19){//INSERT MAXHEAP
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            string input = line.substr(15);
            num = stoi(input);//converting string to int
            maxHeap.insert(num);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"INSERT MAXHEAP "<< num <<" time: "<< duration.count()<<std::endl;
        }

        if (c==20){//INSERT MINHEAP
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            string input = line.substr(15);
            num = stoi(input);//converting string to int
            minHeap.insert(num);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"INSERT MINHEAP "<< num <<" time: "<< duration.count()<<std::endl;
        }

        if (c==21){//INSERT AVLTREE
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            string input = line.substr(15);
            num = stoi(input);//converting string to int
            avlTree.insert(num);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"INSERT AVLTREE "<< num <<" time: "<< duration.count()<<std::endl;
        }

        if(c==22){//INSERT HASHTABLE
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            string input = line.substr(17);
            num = stoi(input);//converting string to int
            hashTable.insert(num);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"INSERT HASHTABLE "<< num <<" time: "<< duration.count()<<std::endl;
        }
        if(c==23){//INSERT GRAPH
            int num1, num2, weight ;
            auto start = std::chrono::high_resolution_clock::now();
            string input = line.substr(13);
            istringstream iss(input);
            iss >> num1 >> num2 >> weight;
            graph.insert(num1, num2, weight);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"INSERT GRAPH "<< num1 <<", "<< num2 << ", weight: "<< weight << " time: "<< duration.count()<<std::endl;
        }
        if (c==24){//DELETEMIN MINHEAP
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            num = minHeap.extractMin();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"DELETEMIN MINHEAP "<< num <<" time: "<< duration.count()<<std::endl;
        }

        if (c==25){//DELETEMAX MAXHEAP
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            num = maxHeap.extractMax();
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"DELETEMIN MAXHEAP "<< num <<" time: "<< duration.count()<<std::endl;
        }

        if (c==26){//DELETE AVLTREE
            int num;
            auto start = std::chrono::high_resolution_clock::now();
            string input = line.substr(15);
            num = stoi(input);//converting string to int
            avlTree.remove(num);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"DELETE AVLTREE "<< num <<" time: "<< duration.count()<<std::endl;
        }
        if(c==27){//DELETE GRAPH
            int num1, num2;
            auto start = std::chrono::high_resolution_clock::now();
            string input = line.substr(13);
            istringstream iss(input);
            iss >> num1 >> num2;
            graph.deleteEdge(num1, num2);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            output<<"DELETE GRAPH "<< num1 <<", "<< num2 << " time: "<< duration.count()<<std::endl;
        }
    }
    output.close();
    inputFile.close(); // Κλείσιμο του αρχείου μετά το πέρας της ανάγνωσης
    return 0;
}
