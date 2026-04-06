# Data_Structures
______________________________________________________________
A University project on the subject of data structures in c++ 
_______________________________________________________________
# 🚀 Data Structures & Performance Analysis in C++

## 📌 Overview

This project implements core data structures **from scratch in C++** and evaluates their performance through a command-driven system.
Each operation is executed and timed, allowing comparison between different structures.

---

## 🧠 Implemented Structures

All data structures and their methods were **fully developed collaboratively**:

* **Min Heap / Max Heap** → insert, extract, size, build
* **AVL Tree** → insert, delete, search, find min, self-balancing
* **Hash Table** → insert, search, size
* **Graph** → insert/delete edge, shortest path, spanning tree, connected components

---

## ⚙️ How It Works

The program reads commands from `commands.txt`, executes them, and writes results to `output.txt`.

### Example

```
BUILD MINHEAP data.txt
INSERT AVLTREE 42
SEARCH HASHTABLE 15
```

Each command:

* Executes the operation
* Measures time using `std::chrono`
* Logs the result

---

## ⏱️ Performance

Execution time is measured in microseconds using:

```
std::chrono::high_resolution_clock
```

---

## 👨‍💻 Authors

* George Albanidis
* Nikiforos Grekos

> All data structures were implemented from scratch as part of this project.

---

## 🎯 Purpose

* Understand internal workings of data structures
* Compare performance in practice
* Strengthen C++ and algorithm design skills

---

## 🛠️ Technologies

* C++
* File handling (`fstream`)
* Time measurement (`chrono`)

---

## ⭐ Highlights

* Custom implementations (no STL for core logic)
* Performance-focused design
* Clean, modular structure

