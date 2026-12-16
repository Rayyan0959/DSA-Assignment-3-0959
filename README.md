# DSA Assignment 3: Emergency Ambulance Dispatch System

- **Student Name:** Rayyan Elahi
- **Roll Number:** F24-0959
- **Course:** Data Structures and Algorithms (Post-Midterm Assignment 3)
- **Assigned System (U = 9):** Emergency Ambulance Dispatch System

## Project Description
A menu-driven C++ application implementing fundamental data structures from scratch (without STL containers) to simulate an Emergency Ambulance Dispatch System using personalized roll-number parameters ($RR=59, T=5, U=9, N=12$).

## Implemented Data Structures & Operations
1. **Queue (Singly Linked List):** `enqueue()`, `dequeue()`, `front()`, `isEmpty()`, `display()`.
2. **Priority Queue (Sorted Singly Linked List):** Priority-ordered insertion (1 = Highest, 3 = Normal) with FIFO stability for equal priorities, `serveNext()`, `display()`.
3. **Deque (Doubly Linked List):** `insertFront()`, `insertRear()`, `deleteFront()`, `deleteRear()`, `display()`.
4. **Searching & Sorting (Arrays):** Linear Search, Selection Sort by Record ID, and Iterative Binary Search with step-by-step `low`, `mid`, `high` tracking.

## Compilation and Execution
```bash
g++ -std=c++11 Source_Code/Assignment3.cpp -o Assignment3
./Assignment3
