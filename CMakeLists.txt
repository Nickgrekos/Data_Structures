cmake_minimum_required(VERSION 3.27)
project(domes_2024)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(domes_2024
        AVLTree.cpp
        AVLTree.h
        graph.cpp
        graph.h
        hashTable.cpp
        hashTable.h
        main.cpp
        maxHeap.cpp
        maxHeap.h
        miniHeap.cpp
        miniHeap.h)