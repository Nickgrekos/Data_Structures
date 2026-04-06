# Data_Structures
______________________________________________________________
A University project on the subject of data structures in c++ 
_______________________________________________________________

## 📌 Overview
This project is a comprehensive implementation and evaluation of fundamental data structures in C++. The goal is to build each structure from scratch and analyze their performance through a unified command-driven system.

The program reads commands from an input file and executes operations on different data structures while measuring execution time.

---

## 🚀 Features

- Custom implementation of core data structures:
  - Min Heap
  - Max Heap
  - AVL Tree
  - Graph
  - Hash Table

- Command-based execution system
- Performance measurement using high-resolution timers
- File-based input/output handling
- Support for multiple operations per structure

---

## 🧠 Implemented Data Structures

All data structures **were fully implemented from scratch**, including their internal logic and methods:

### 🔹 Min Heap / Max Heap
- Insert
- Extract Min / Max
- Get Size
- Build from dataset

### 🔹 AVL Tree
- Self-balancing binary search tree
- Insert
- Delete
- Search
- Find Minimum
- Get Size

### 🔹 Hash Table
- Insert
- Search
- Get Size

### 🔹 Graph
- Insert Edge
- Delete Edge
- Compute Shortest Path
- Compute Spanning Tree
- Find Connected Components
- Get number of vertices and edges

---

## ⚙️ How It Works

The program reads commands from a file (`commands.txt`) such as:


BUILD MINHEAP file.txt
INSERT AVLTREE 10
SEARCH HASHTABLE 25


Each command:
1. Triggers the corresponding data structure operation
2. Measures execution time using `std::chrono`
3. Writes the result to `output.txt`

---

## 📊 Performance Measurement

Execution time is measured in microseconds for each operation using:

```cpp
std::chrono::high_resolution_clock
