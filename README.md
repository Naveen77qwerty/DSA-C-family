# DSA in C Family

113 data structures and algorithms, each written twice: once in C and once in C++.
I wrote them to learn how each one works.

> **Want to see them run?** [AlgoViz](https://github.com/Naveen77qwerty/Algoviz) animates every one
> of them step by step in your terminal. [More below](#see-them-run-algoviz).

## What's inside

`C/` and `C++/` mirror each other: every C file has a C++ twin at the same path.

| Topic | Programs | Code |
| --- | --- | --- |
| Sorting (14) | Bubble, insertion and selection (plus recursive versions), merge (top-down, bottom-up, multithreaded), quick (recursive, iterative), heap, counting, radix, bucket, tree sort | [C](C/sorting_algorithms) · [C++](C++/sorting_algorithms) |
| Searching (7) | Linear and binary (plus recursive versions), jump, order-agnostic binary, search in a row- and column-sorted matrix | [C](C/Searching_algorithms) · [C++](C++/Searching_algorithms) |
| Linked lists (6) | Singly, doubly, circular singly, circular doubly, skip list, Floyd's cycle detection | [C](C/data_structures/linear/linked_lists) · [C++](C++/data_structures/linear/linked_lists) |
| Stacks and queues (5) | Stack, queue, circular queue, deque, array priority queue | [C](C/data_structures/linear/stack_&_queues) · [C++](C++/data_structures/linear/stack_&_queues) |
| Trees (12) | Binary tree, BST, AVL, red-black, B-tree, B+ tree, Fenwick, segment, Patricia, rope, Merkle, BSP | [C](C/data_structures/non-linear/Trees) · [C++](C++/data_structures/non-linear/Trees) |
| Other structures (9) | Five graph representations, heap and BST priority queues, disjoint set (union-find), Bloom filter | [C](C/data_structures/non-linear) · [C++](C++/data_structures/non-linear) |
| Traversal (14) | BFS, DFS (recursive, iterative), topological sort (Kahn's, DFS), cycle detection (directed, undirected), bipartite check, Tarjan's and Kosaraju's SCC, binary tree traversals (recursive, iterative, Morris), Floyd's cycle detection | [C](C/Algorithms/Traversal) · [C++](C++/Algorithms/Traversal) |
| Dynamic programming (18) | Fibonacci, coin change, 0/1 knapsack, LCS, LIS, edit distance, matrix chain multiplication, subset sum, Bellman-Ford, Floyd-Warshall. Eight also come in top-down and space-optimised versions | [C](C/Algorithms/DP) · [C++](C++/Algorithms/DP) |
| Greedy (10) | Activity selection, coin change, fractional knapsack, Huffman coding, Kadane's, Dijkstra's, Prim's, Kruskal's, Borůvka's, Gale-Shapley | [C](C/Algorithms/Greedy) · [C++](C++/Algorithms/Greedy) |
| Backtracking (5) | N-Queens (and a bitmask version), Sudoku, graph colouring, Hamiltonian cycle | [C](C/Algorithms/Backtracking) · [C++](C++/Algorithms/Backtracking) |
| Branch and bound (5) | A\*, job assignment, 0/1 knapsack, N-Queens, travelling salesman | [C](C/Algorithms/BranchAndBound) · [C++](C++/Algorithms/BranchAndBound) |
| Divide and conquer (5) | Binary search, closest pair of points, Karatsuba, QuickHull, Strassen | [C](C/Algorithms/DivideAndConquer) · [C++](C++/Algorithms/DivideAndConquer) |
| Strings (3) | KMP, Rabin-Karp, Boyer-Moore | [C](C/Algorithms/Strings) · [C++](C++/Algorithms/Strings) |

## Build and run

Each program is one file, built with one command. There's no build system to set up:

```sh
gcc -Wall C/sorting_algorithms/non-linear/Quick_sort.c -o quick_sort
./quick_sort

g++ -std=c++17 -Wall C++/sorting_algorithms/non-linear/Quick_sort.cpp -o quick_sort
./quick_sort
```

- Add `-lm` for `ClosestPairOfPoints.c`, `Karatsuba.c` and `JumpSearch.c`.
- Put quotes around paths that contain `&` or `+`, such as `"C/data_structures/linear/stack_&_queues/Stack.c"`.
- 25 files have no `main`. They are building blocks: the four basic linked lists, the stacks and
  queues, the graph representations, the priority queues, six of the trees, and BFS, DFS and
  Dijkstra's. Compile them with `-c`, or include them from a `main` of your own.

### Not working yet

- Seven C files don't compile with current GCC or Clang: the four basic linked lists, `Deque.c`,
  `BinarySearchTree.c` and `BinaryTree.c`.
- Six C++ files are empty: `Stack.cpp`, `Queue.cpp`, `CircularQueue.cpp`, `Deque.cpp`,
  `CircularSinglyLinkedList.cpp` and `CircularDoublyLinkedList.cpp`.

AlgoViz has fixed copies of all of them, listed in its
[CHANGES.md](https://github.com/Naveen77qwerty/Algoviz/blob/main/third_party/dsa/CHANGES.md).

## See them run: AlgoViz

<a href="https://github.com/Naveen77qwerty/Algoviz"><img src="https://raw.githubusercontent.com/Naveen77qwerty/Algoviz/main/assets/algoviz.png" alt="AlgoViz: DSA, step by step" width="560"></a>

[AlgoViz](https://github.com/Naveen77qwerty/Algoviz) is a terminal app built on this repo. It
animates all 113 programs step by step: bars swap in a sort, a DP table fills in, a red-black tree
rebalances, a graph lights up node by node. You can step forward and back, change the speed, type
your own input, and flip to each program's C and C++ source.

Its tests check every animation against its copy of this code, under AddressSanitizer and UBSan.

## License

[Apache-2.0](LICENSE)
