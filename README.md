# CS212 Project 08 - Peer Tutoring Platform

Misr University for Science and Technology - College of Information Technology
CS212 Data Structures - Fall 2026/2027 - Sections E1 & E2 - Team 8

**Team Leader:** Yusuf Ayman Abul-Ala Hussein (200067720)

A C++ console program for a peer tutoring desk. The coordinator saves tutors, adds tutoring requests from students, serves the requests in the order they arrived with a tutor who teaches the same subject, and keeps a history of the completed sessions with undo.

## Folders

```
CS212_PeerTutoring_Final/
  PeerTutoring.sln, PeerTutoring.vcxproj   Visual Studio project
  Source_Code/              source files (.h and .cpp)
  Tests/                    test inputs, real outputs and test_cases.md
  Screenshots/              screenshots of the program running
  Report/                   CS212_PeerTutoring_Team08_Report.docx
  Individual_Submissions/   one txt file for each student
```

## Source files

| File | Content |
|---|---|
| `Models.h` | `Tutor` and `Request` structs, `CAPACITY` |
| `Stack.h/.cpp` | Array stack of completed request IDs (session history) |
| `Queue.h/.cpp` | Circular queue of pending request IDs |
| `LinkedList.h/.cpp` | Singly linked list of tutors |
| `BST.h/.cpp` | Binary search tree of requests (key = request ID) |
| `Algorithms.h/.cpp` | Linear search by subject, insertion sort and binary search by name |
| `InputValidation.h/.cpp` | `readNumber`, `readId`, `readLine` |
| `Platform.h/.cpp` | Platform class that connects all structures and the menu |
| `main.cpp` | Creates a `Platform` object and calls `menu()` |

## How to run

**Visual Studio 2026:** open `PeerTutoring.sln`, choose Debug and x64, Build Solution (Ctrl+Shift+B), then run with Ctrl+F5.

**g++:**

```
g++ -std=c++17 Source_Code/*.cpp -o peertutoring
```

## Menu

| Option | Feature | Data structure |
|---|---|---|
| 1 - 4 | Add, update, delete, display tutors | Linked List |
| 5 - 9 | Add, update, cancel, find request, display requests (inorder / preorder / postorder) | BST + Queue |
| 10 - 11 | Display pending queue, complete oldest request | Queue + Stack |
| 12 - 14 | Display session history, latest completed session, undo last completed session | Stack |
| 15 | Find tutors by subject | Linear Search |
| 16 | Sort tutors by name | Insertion Sort |
| 17 | Search tutor by name | Binary Search |
| 18 | Counts | All |
| 19 | Exit | - |

## Rules

- IDs must be positive and unique. Names and subjects cannot be empty.
- Numbers must be whole numbers only ("abc", "4abc" and "2.5" are refused).
- A request is served only by a tutor who teaches the same subject.
- Completed requests cannot be updated or cancelled.
- A tutor with completed sessions cannot be deleted and its subject cannot be changed.
- Undo makes the last completed request pending again at the end of the queue.

## Tests

Each test file can be run from the project folder (cmd):

```
out\x64\Debug\PeerTutoring.exe < Tests\test1_tutors_list_input.txt
```

The real output of each test is saved in the matching `_output.txt` file. There are 10 test files and 40 cases (normal and edge cases, including full queue, full stack and circular queue wraparound). All cases are listed in `Tests/test_cases.md`.

## Team

| Member | ID | Section | Role |
|---|---|---|---|
| Yusuf Ayman Abul-Ala Hussein (Leader) | 200067720 | E1 | Complete oldest request, input validation, tests |
| Salah Hisham Saber Mohamed Elmolla | 200067173 | E2 | Queue and pending requests |
| Sara Mohamed Ali Behairy Aboelkheir | 200067741 | E1 | Menu, integration, README and report |
| Logina Ahmed Ramzy Mohamdi Mohamed | 200067752 | E1 | Tutor linked list |
| Fadia Khaled Ahmed Sanusi Hassan | 200069166 | E1 | Stack and session history |
| Noura Nabil Abdeen Sakr | 200091363 | E2 | Request BST, searching and sorting |

## Limitations

- Fixed capacity: the queue and the stack hold at most 100 IDs (`CAPACITY`). When the queue is full a new request is refused, and when the history is full no more requests can be completed until a session is undone.
- Strict FIFO: only the oldest pending request can be completed. If no tutor teaches its subject, the requests behind it wait too.
- Undo: only the last completed session can be undone, the request goes to the end of the queue (not its old place), undo is refused when the queue is full, and there is no redo.
- Searching: subject and name matching is exact and case-sensitive, search by name shows one tutor even if two tutors have the same name, and requests can be found by ID only.
- Data is not saved to a file, and the BST is not balanced.
