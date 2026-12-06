# Test Cases - Peer Tutoring Platform

Each test file can be run from the project folder like this (cmd):

```
out\x64\Debug\PeerTutoring.exe < Tests\test1_tutors_list_input.txt
```

The real output of every run is saved in the matching `_output.txt` file.

Type: **Normal** = normal use of the program, **Edge** = empty structures, duplicates, wrong or missing data and other special cases.

| # | Test | Type | Input | Expected result | Actual result | Status |
|---|------|------|-------|-----------------|---------------|--------|
| 1 | Add tutor | Normal | 1 → ID 3, Omar Khaled, Math | Tutor added to the linked list | Tutor added successfully | Pass |
| 2 | Duplicate tutor ID | Edge | 1 → ID 1 again | Refused | Error: tutor ID 1 already exists | Pass |
| 3 | Display tutors | Normal | 4 | All tutors in list order | Tutors (4): Omar, Sara, Ahmed, Layla | Pass |
| 4 | Update tutor | Normal | 2 → ID 1, Sara Adel, Chemistry | Name and subject changed | Tutor updated successfully | Pass |
| 5 | Delete tutor | Normal | 3 → ID 4 | Node removed from the list | Tutor deleted successfully, Tutors (3) | Pass |
| 6 | Find tutors by subject | Normal | 15 → Math | Linear search shows every Math tutor | Omar Khaled, Ahmed Ali | Pass |
| 7 | Sort tutors by name | Normal | 16 | Insertion sort, A to Z | Ahmed Ali, Omar Khaled, Sara Adel | Pass |
| 8 | Search tutor by name | Normal / Edge | 17 → Sara Adel, 17 → Mona | Found / not found | Tutor found (Binary Search) / No tutor with this name | Pass |
| 9 | Add request | Normal | 5 → ID 20, Ali Hassan, Math | Added to the BST and the queue | Request added. Position in queue: 1 | Pass |
| 10 | Duplicate request ID | Edge | 5 → ID 10 again | Refused | Error: request ID 10 already exists | Pass |
| 11 | Find request by ID | Normal / Edge | 8 → 25, 8 → 99 | Found / not found | Request found ... / Request not found | Pass |
| 12 | BST traversals | Normal | 9 after adding 20, 10, 30, 25 | Inorder sorted by ID, pre and post order shown | Inorder 10,20,25,30 / Preorder 20,10,30,25 / Postorder 10,25,30,20 | Pass |
| 13 | Update pending request | Normal | 6 → ID 10, Mona Samy, Math | Student and subject changed | Request updated successfully | Pass |
| 14 | Cancel request (BST node with two children) | Edge | 7 → 20 | Removed from the queue and the BST | Inorder 10,25,30 / Preorder 25,10,30 | Pass |
| 15 | Queue keeps order after cancel | Normal | 10 | 10, 30, 25 | Pending requests: 10, 30, 25 | Pass |
| 16 | FIFO order | Normal | 10 after adding 101, 102, 103 | Oldest first | 101, 102, 103 | Pass |
| 17 | Tutor with wrong subject | Edge | 11 → tutor 2 (Physics) for a Math request | Refused | This tutor does not teach Math | Pass |
| 18 | Tutor not found | Edge | 11 → tutor 9 | Refused | Tutor not found | Pass |
| 19 | Complete oldest request | Normal | 11 → tutor 1 | Request completed, pushed to the stack | Request 101 completed with tutor Ahmed Ali | Pass |
| 20 | No tutor for the subject | Edge | 11 when the oldest request is Chemistry | Refused, request stays in the queue | No tutor available for Chemistry | Pass |
| 21 | Session history (LIFO) | Normal | 12 after completing 1 then 2 | Latest first | 2, then 1 | Pass |
| 22 | Latest completed session | Normal | 13 | Top of the stack (peek) | Latest completed session: ID 2 | Pass |
| 23 | Undo last completed session | Normal | 14 | Request 2 pending again at the end of the queue | Undo: request 2 is pending again | Pass |
| 24 | Undo on empty stack | Edge | 14 at start | Message | Nothing to undo | Pass |
| 25 | Empty structures | Edge | 4, 9, 10, 11, 12, 13, 16 at start | Safe messages, no crash | No tutors / No requests yet / No pending requests / Session history is empty | Pass |
| 26 | Invalid menu input | Edge | "abc", 99, -1 | Ask again / Invalid choice | Enter a whole number / Invalid choice | Pass |
| 27 | Invalid IDs and empty text | Edge | -5, 0, empty name, blank subject | Refused until valid | ID must be greater than 0 / This field cannot be empty | Pass |
| 28 | Delete tutor with completed session | Edge | 3 → 1 | Refused | Cannot delete: this tutor has completed sessions | Pass |
| 29 | Change subject of a used tutor | Edge | 2 → 1, new subject Physics | Refused (name only change is allowed) | Cannot change the subject ... | Pass |
| 30 | Update or cancel a completed request | Edge | 6 → 50, 7 → 50 | Both refused | Completed requests cannot be updated / Cannot cancel ... | Pass |
| 31 | Undo then delete | Normal | 14, 3 → 1, 7 → 50 | Allowed after the undo | Tutor deleted successfully / Request 50 cancelled and deleted | Pass |
| 32 | Counts | Normal | 18 | Size of every structure | Tutors 1, Requests 3, Pending 2, Completed 1 | Pass |
| 33 | Exit | Normal | 19 | Program ends safely | Goodbye | Pass |
| 34 | Queue overflow | Edge | add requests 1 - 100, then 5 again | Refused before asking for the ID, no crash | Pending queue is full | Pass |
| 35 | Undo with a full queue | Edge | 11 → complete request 1, 5 → add 101 (queue is full again), then 14 | Refused, the session stays in the stack | Cannot undo: pending queue is full | Pass |
| 36 | Circular queue wraparound | Edge | 10, then 11 (after 35) | Request 101 is saved in the first array place but shown last; the next served is 2 | Pending: 1. ID 2 ... 99. ID 100, 100. ID 101 / Request 2 completed | Pass |
| 37 | Stack overflow (history full) | Edge | complete requests 1 - 100, add 101, then 11, then 14 | Refused, request 101 stays pending; undo still works | Session history is full / Undo: request 100 is pending again / Pending 2, Completed 99 | Pass |
| 38 | FIFO after cancellation | Normal | add 10, 20, 30, 40, 7 → 20, 10, then 11 three times | Order 10, 30, 40 is kept | Pending: 10, 30, 40 / Request 10, then 30, then 40 completed | Pass |
| 39 | LIFO after multiple sessions | Normal | 12, 13, 14, 12, 10 (after 38) | Latest first, undo pops the last session | History 40, 30, 10 / Latest: 40 / Undo: request 40 is pending again / History 30, 10 / Pending: 40 | Pass |
| 40 | Number with letters or a decimal point | Edge | "4abc", "2.5", then 4 at the menu; "5x" as tutor ID | Refused, ask again; the whole number is accepted | Enter a whole number (3 times) / No tutors / Tutor added successfully | Pass |

Total: 40 cases (20 normal, 18 edge, 2 that test both), all passed.

## Project scenarios (beyond add / delete / update)

**Scenario 1 - Serving the requests (Queue + BST + Linked List + Stack).** Requests are added and wait in the queue. Option 11 takes the oldest request, searches the tutors of the same subject (linear search), refuses a wrong tutor, then completes the request and pushes it to the session history. If no tutor teaches the subject, the request stays in the queue. File: `test3_queue_complete_input.txt` (cases 16 - 20).

**Scenario 2 - Undo and keeping the data correct (Stack + Queue + BST + Linked List).** Completed sessions are shown latest first. A tutor with completed sessions cannot be deleted and a completed request cannot be changed. Undo pops the last session, the request becomes pending again at the end of the queue, and after that the delete is allowed. Files: `test4_history_undo_input.txt` and `test6_protection_input.txt` (cases 21 - 24, 28 - 31).

**Scenario 3 - Full capacity and the circular queue (Queue + Stack + BST).** The queue and the stack hold 100 IDs (CAPACITY). When the queue is full a new request is refused and undo is refused too, because the request could not go back to the queue. After the oldest request is completed, the next request is saved in the first place of the array (wraparound) but it is still served last. When the history stack is full, no more requests can be completed until a session is undone. Files: `test7_queue_capacity_input.txt` and `test8_history_full_input.txt` (cases 34 - 37).

## Test files

| File | Covers cases |
|------|--------------|
| test1_tutors_list_input.txt | 1 - 8, 33 |
| test2_requests_bst_input.txt | 9 - 15, 33 |
| test3_queue_complete_input.txt | 16 - 20, 33 |
| test4_history_undo_input.txt | 21 - 24, 32, 33 |
| test5_invalid_empty_input.txt | 25 - 27, 33 |
| test6_protection_input.txt | 28 - 31, 33 |
| test7_queue_capacity_input.txt | 34 - 36, 33 |
| test8_history_full_input.txt | 37, 33 |
| test9_fifo_lifo_input.txt | 38, 39, 33 |
| test10_number_format_input.txt | 40, 33 |
