# Campus Emergency Response System (CS-214 DSA Project)

A modular, console-based C++ Data Structures & Algorithms application built for GIKI CS-214 (Batch 35, BSCS). Students can report campus emergencies, Response Teams accept and resolve dispatches, and Administrators manage teams, priority-based dispatch, waiting queues, search/sorting, analytics, undo history, and campus routing.

## Architecture & Custom Data Structures

All data structures are implemented manually without STL containers (`std::vector`, `std::map`, `std::queue`, `std::stack`, `std::priority_queue`, or `std::sort` are not used):

- **Singly Linked List (`SinglyLinkedList.h`)**: Single primary owner of `Incident` and `User` records (`O(1)` tail append, recursive conditional count).
- **Hash Table (`HashTable.h`)**: Separate-chaining hash map for `O(1)` average lookup of `User*` by `userId` and `Incident*` by `incidentId`.
- **Binary Search Tree (`BST.h`)**: Recursive BST indexing `Incident*` pointers by `incidentId` (`O(log n)` average search, recursive in-order traversal).
- **Max-Heap (`MaxHeap.h`)**: Array-based binary Max-Heap storing Urgent incidents (`Severity 3–5`) prioritized by `severity DESC` with FIFO `arrivalOrder ASC` tie-breaking.
- **Array-based FIFO Queue (`ArrayQueue.h`)**: Circular buffer managing Normal incidents (`Severity 1–2`) in arrival order.
- **Linked-List Queue (`LinkedQueue.h`)**: Dynamic FIFO queue managing `Pending` incidents waiting for an available matching team, plus BFS traversal.
- **Circular Linked List (`CircularLinkedList.h`)**: Manages `ResponseTeam` units with a persistent round-robin cursor for fair rotation.
- **Doubly Linked List (`DoublyLinkedList.h`)**: Stores `Resolved` incidents for interactive forward/backward history browsing.
- **Array-based Stack (`ArrayStack.h`)**: Stores state snapshots (`UndoAction`) for Administrator Undo (`O(1)` push/pop).
- **Linked-List Stack (`LinkedStack.h`)**: Stores LIFO recent activity history (`O(1)` push/pop).
- **Recursive Merge Sort (`MergeSort.h`)**: `O(n log n)` sorting of `Incident*` pointers by severity, status lifecycle, or arrival order.
- **Campus Location Graph (`CampusGraph.h` / `CampusGraph.cpp`)**: Adjacency-list campus network using BFS (`O(V + E)`) to compute shortest routes and response ETA.

## Compilation & Execution

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude main.cpp src/User.cpp src/ResponseTeam.cpp src/Incident.cpp src/CampusGraph.cpp src/EmergencySystem.cpp -o CampusEmergencyResponse.exe
./CampusEmergencyResponse.exe
```

## Demo Credentials

| Role | User ID | Password | Unit / Name |
| :--- | :--- | :--- | :--- |
| Administrator | `admin` | `admin123` | System Administrator |
| Student | `2025849` | `pass123` | Taskeen Siraj |
| Student | `2025102` | `pass123` | Ayesha Khan |
| Response Team | `TM-101` | `team123` | Alpha Medical Unit (Medical) |
| Response Team | `TM-102` | `team123` | Blaze Fire Squad (Fire) |
| Response Team | `TM-103` | `team123` | Volt Tech Unit (Electrical/Technical) |
| Response Team | `TM-104` | `team123` | Campus Patrol Alpha (Security) |
| Response Team | `TM-105` | `team123` | Support Delta (General Assistance) |
| Response Team | `TM-106` | `team123` | Campus Patrol Bravo (Security) |

