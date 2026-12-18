# BFS & DFS Algorithm Reference

==================================================
       BREADTH-FIRST SEARCH (BFS) - QUEUE
==================================================
Purpose : Level-by-level traversal, shortest path
          in unweighted graphs.
Data    : FIFO Queue + visited set/array.
Time    : O(V + E)    |    Space: O(V)

Steps:
1. Mark `start` as visited and enqueue `start`.
2. While queue is not empty:
   a. Dequeue `u` from the front and record/process `u`.
   b. For each neighbor `v` of `u`:
      - If `v` is not visited:
        * Mark `v` as visited.
        * Enqueue `v` to the back.

==================================================
        DEPTH-FIRST SEARCH (DFS) - STACK
==================================================
Purpose : Deep branch exploration, cycle detection,
          topological sorting, connected components.
Data    : LIFO Stack (or recursion) + visited set/array.
Time    : O(V + E)    |    Space: O(V)

Steps (Iterative):
1. Push `start` onto the stack.
2. While stack is not empty:
   a. Pop `u` from the top.
   b. If `u` is already visited, skip it.
   c. Mark `u` as visited and record/process `u`.
   d. For each neighbor `v` of `u` (in reverse order
      to match recursive traversal order):
      - If `v` is not visited, push `v`.

Steps (Recursive):
1. Function dfs(u):
   a. Mark `u` as visited and record/process `u`.
   b. For each neighbor `v` of `u`:
      - If `v` is not visited, call dfs(v).