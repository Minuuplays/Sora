#pragma once
#include "SoraString.h"
#include "SoraArray.h"
#include <cstring>


struct KnowledgeEntry {
    const char* triggers[12];
    int  triggerCount;
    const char* topic;
    const char* answer;
};


class DSAKnowledgeBase {
private:
    static const int MAX_ENTRIES  = 200;
    static const int MAX_KEYWORDS = 512;  

    KnowledgeEntry entries[MAX_ENTRIES];
    int            count;

    // Keyword dictionary
    const char* kwDict[MAX_KEYWORDS];
    int         kwCount;

    int* M;

    int kwIndex(const char* kw) {
        for (int i = 0; i < kwCount; i++)
            if (strcmp(kwDict[i], kw) == 0) return i;
        if (kwCount < MAX_KEYWORDS) { kwDict[kwCount] = kw; return kwCount++; }
        return -1;
    }

    void add(const char* topic, const char* answer,
             const char* t0,  const char* t1  = nullptr,
             const char* t2  = nullptr, const char* t3  = nullptr,
             const char* t4  = nullptr, const char* t5  = nullptr,
             const char* t6  = nullptr, const char* t7  = nullptr,
             const char* t8  = nullptr, const char* t9  = nullptr,
             const char* t10 = nullptr, const char* t11 = nullptr)
    {
        if (count >= MAX_ENTRIES) return;
        int i = count;
        KnowledgeEntry& e = entries[i];
        e.topic        = topic;
        e.answer       = answer;
        e.triggerCount = 0;
        const char* ts[] = {t0,t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11};
        for (int j = 0; j < 12 && ts[j]; j++) {
            e.triggers[e.triggerCount++] = ts[j];
            int k = kwIndex(ts[j]);
            if (k >= 0) M[k * MAX_ENTRIES + i] = 1;
        }
        count++;
    }

public:
    DSAKnowledgeBase() : count(0), kwCount(0) {
        M = new int[MAX_KEYWORDS * MAX_ENTRIES];
        memset(M, 0, MAX_KEYWORDS * MAX_ENTRIES * sizeof(int));
        populate();
    }
    ~DSAKnowledgeBase() { delete[] M; }

    SoraString query(const SoraString& input) const {
        return query(input, nullptr);
    }

    SoraString query(const SoraString& input, SoraString* matchedTopic) const {
        SoraString low = input.toLower();

        // Step 1: build query vector Q
        int Q[MAX_KEYWORDS];
        memset(Q, 0, sizeof(Q));
        for (int k = 0; k < kwCount; k++)
            if (low.containsCI(kwDict[k])) Q[k] = 1;

        // Step 2: S = Q * M
        int S[MAX_ENTRIES];
        memset(S, 0, sizeof(S));
        for (int k = 0; k < kwCount; k++) {
            if (Q[k] == 0) continue;
            for (int i = 0; i < count; i++)
                S[i] += M[k * MAX_ENTRIES + i];   // Q[k]=1 so just add M[k][i]
        }

        // Step 3: find highest score
        int bestScore = 0, bestIdx = -1;
        for (int i = 0; i < count; i++) {
            if (S[i] > bestScore) { bestScore = S[i]; bestIdx = i; }
        }

        if (bestIdx >= 0 && bestScore > 0) {
            if (matchedTopic) *matchedTopic = SoraString(entries[bestIdx].topic);
            return SoraString(entries[bestIdx].answer);
        }
        return SoraString("");
    }

    void listTopics() const {
        printf("\n  Available DSA topics:\n");
        printf("  %-40s  %-40s\n", "--------------------------------------", "--------------------------------------");
        for (int i = 0; i < count; i += 2) {
            if (i + 1 < count)
                printf("  %-40s  %s\n", entries[i].topic, entries[i+1].topic);
            else
                printf("  %s\n", entries[i].topic);
        }
        printf("\n");
    }

    int getCount()   const { return count; }
    int getKwCount() const { return kwCount; }

    static SoraString baseKey(const SoraString& topic) {
        SoraString low = topic.toLower();
        int dashPos = -1;
        for (int i = 0; i < low.length() - 1; i++) {
            if (low[i] == '-' && low[i+1] == ' ') { dashPos = i; break; }
            if (low[i] == ' ' && low[i+1] == '-') { dashPos = i; break; }
        }
        SoraString head = (dashPos >= 0) ? SoraString("") : low;
        if (dashPos >= 0) {
            char* buf = new char[dashPos + 1];
            for (int i = 0; i < dashPos; i++) buf[i] = low[i];
            buf[dashPos] = '\0';
            head = SoraString(buf);
            delete[] buf;
        }
        return head.trim();
    }

    
    void populate() {

        // ARRAYS
        
        add("Array - Definition",
            "An array is a contiguous block of memory that stores elements of the same type.\n"
            "  Each element is accessible in O(1) time via an index.\n"
            "  Memory layout: [e0][e1][e2]...[en-1], base address + i * sizeof(type).\n"
            "  Static arrays have a compile-time fixed size. Dynamic arrays grow at runtime.\n"
            "  Key properties: random access O(1), insertion/deletion O(n), cache-friendly.",
            "array", "arrays", "what is array", "define array");

        add("Array - Time Complexity",
            "Array time complexities:\n"
            "  Access by index    : O(1)\n"
            "  Search (unsorted)  : O(n)  - linear scan\n"
            "  Search (sorted)    : O(log n) - binary search\n"
            "  Insert at end      : O(1) amortized (dynamic array)\n"
            "  Insert at position : O(n)  - shift elements right\n"
            "  Delete at position : O(n)  - shift elements left\n"
            "  Delete at end      : O(1)\n"
            "  Space complexity   : O(n)",
            "array complexity", "array time", "array operation");

        add("Array - 2D Array",
            "A 2D array is an array of arrays, representing a matrix.\n"
            "  Row-major storage (C/C++): element [i][j] is at base + (i*cols + j) * sizeof(T).\n"
            "  Column-major storage (Fortran): element [i][j] is at base + (j*rows + i) * sizeof(T).\n"
            "  Access: O(1). Traversal: O(rows * cols).\n"
            "  Common uses: matrix operations, grid-based problems, dynamic programming tables.",
            "2d array", "two dimensional", "matrix array", "multidimensional");

        add("Array - Prefix Sum",
            "Prefix sum (cumulative sum) array: prefix[i] = a[0] + a[1] + ... + a[i].\n"
            "  Build: O(n). Query range sum [l,r] = prefix[r] - prefix[l-1]: O(1).\n"
            "  Useful for range sum queries, subarray problems.\n"
            "  2D prefix sum: prefix[i][j] = sum of all elements in rectangle (0,0) to (i,j).\n"
            "  2D query: sum(r1,c1,r2,c2) = P[r2][c2] - P[r1-1][c2] - P[r2][c1-1] + P[r1-1][c1-1].",
            "prefix sum", "cumulative sum", "range sum", "prefix array");

        add("Array - Sliding Window",
            "Sliding window technique: maintain a window [l, r] over the array.\n"
            "  Fixed window: move both l and r together. Window sum update: O(1) per step.\n"
            "  Variable window: expand r until condition fails, shrink l to restore condition.\n"
            "  Overall time: O(n) since each element enters and leaves the window at most once.\n"
            "  Classic problems: maximum sum subarray of size k, longest substring without repeats,\n"
            "  minimum window substring, count subarrays with given sum.",
            "sliding window", "window technique", "two pointer window");

        add("Array - Kadane's Algorithm",
            "Kadane's Algorithm finds the maximum sum contiguous subarray in O(n) time.\n"
            "  Algorithm:\n"
            "    maxSoFar = a[0], maxEndingHere = a[0]\n"
            "    for i from 1 to n-1:\n"
            "      maxEndingHere = max(a[i], maxEndingHere + a[i])\n"
            "      maxSoFar = max(maxSoFar, maxEndingHere)\n"
            "  Key idea: at each index decide whether to extend the existing subarray or start fresh.\n"
            "  Space: O(1). Handles all-negative arrays by returning the least-negative element.",
            "kadane", "maximum subarray", "max sum subarray", "kadane algorithm");

        // LINKED LIST
       
        add("Linked List - Definition",
            "A linked list is a dynamic data structure where each element (node) stores\n"
            "  data and a pointer to the next node. Nodes are not stored contiguously.\n"
            "  Types:\n"
            "    Singly linked : each node has one 'next' pointer.\n"
            "    Doubly linked : each node has 'next' and 'prev' pointers.\n"
            "    Circular      : last node points back to head.\n"
            "  Advantages: O(1) insert/delete at known position, dynamic size.\n"
            "  Disadvantages: O(n) access (no random access), extra memory for pointers.",
            "linked list", "linkedlist", "what is linked list", "define linked list");

        add("Linked List - Operations & Complexity",
            "Linked list operation complexities:\n"
            "  Access by index     : O(n)  - must traverse from head\n"
            "  Search              : O(n)\n"
            "  Insert at head      : O(1)\n"
            "  Insert at tail      : O(1) with tail pointer, O(n) without\n"
            "  Insert at position  : O(n) to find position, O(1) to link\n"
            "  Delete at head      : O(1)\n"
            "  Delete at position  : O(n) to find, O(1) to unlink\n"
            "  Space               : O(n) + O(n) for pointers",
            "linked list complexity", "linked list operation", "linked list time");

        add("Linked List - Reverse",
            "Reversing a singly linked list iteratively in O(n) time, O(1) space:\n"
            "  prev = null, curr = head\n"
            "  while curr != null:\n"
            "    next = curr->next\n"
            "    curr->next = prev\n"
            "    prev = curr\n"
            "    curr = next\n"
            "  head = prev\n"
            "  Recursive reversal: reverse(node->next) then node->next->next = node; node->next = null.\n"
            "  Recursive: O(n) time, O(n) stack space.",
            "reverse linked list", "linked list reverse", "reversal linked list");

        add("Linked List - Cycle Detection",
            "Floyd's Cycle Detection (Tortoise and Hare) algorithm:\n"
            "  Use two pointers: slow moves 1 step, fast moves 2 steps per iteration.\n"
            "  If they meet, a cycle exists.\n"
            "  To find cycle start: after meeting, reset slow to head; move both 1 step at a time.\n"
            "  They meet at the cycle start.\n"
            "  Proof: if cycle length is C and tail distance is F,\n"
            "  meeting point satisfies 2*dist_slow = dist_fast (mod C).\n"
            "  Time: O(n). Space: O(1).",
            "cycle detection", "floyd cycle", "tortoise hare", "detect cycle", "loop detection");

        add("Linked List - Merge Sort",
            "Merge sort on linked list: preferred over quicksort (no random access).\n"
            "  Steps:\n"
            "    1. Find the middle node using slow/fast pointers.\n"
            "    2. Split the list into two halves.\n"
            "    3. Recursively sort each half.\n"
            "    4. Merge the two sorted halves.\n"
            "  Merge: compare heads, attach the smaller, advance that pointer.\n"
            "  Time: O(n log n). Space: O(log n) recursion stack (no auxiliary array needed).",
            "linked list sort", "merge sort linked list", "sort linked list");

        add("Linked List - Find Middle",
            "Finding the middle node of a linked list using slow/fast pointers:\n"
            "  slow = head, fast = head\n"
            "  while fast != null and fast->next != null:\n"
            "    slow = slow->next\n"
            "    fast = fast->next->next\n"
            "  slow is now at the middle (for even length, lower-middle).\n"
            "  Time: O(n). Space: O(1).\n"
            "  Used in: merge sort, palindrome check, splitting circular lists.",
            "middle linked list", "find middle", "slow fast pointer", "middle node");

        
        // STACK
      
        add("Stack - Definition",
            "A stack is a Last-In First-Out (LIFO) data structure.\n"
            "  Operations: push (insert top), pop (remove top), peek/top (view top).\n"
            "  Implementations: array-based (static/dynamic) or linked-list-based.\n"
            "  Array implementation: push = arr[++top] = val; pop = arr[top--].\n"
            "  Linked-list implementation: push = insert at head; pop = remove head.\n"
            "  All core operations: O(1) time, O(1) space each.\n"
            "  Applications: function call stack, expression evaluation, backtracking,\n"
            "  undo operations, DFS, balanced parentheses, next greater element.",
            "stack", "what is stack", "define stack", "lifo");

        add("Stack - Applications",
            "Key stack applications:\n"
            "  1. Balanced parentheses: push '(' and '{', pop on matching ')' or '}'.\n"
            "  2. Infix to postfix conversion (Shunting-yard algorithm).\n"
            "  3. Postfix evaluation: push operands, pop two on operator, push result.\n"
            "  4. Next Greater Element: use monotonic stack, O(n) solution.\n"
            "  5. Largest rectangle in histogram: O(n) with stack.\n"
            "  6. DFS iterative: push nodes, process, push unvisited neighbors.\n"
            "  7. Function call stack: stores return addresses and local variables.\n"
            "  8. Stock span problem: count consecutive days with lower-or-equal price.",
            "stack application", "stack uses", "stack problems", "stack example");

        add("Stack - Monotonic Stack",
            "A monotonic stack maintains elements in strictly increasing or decreasing order.\n"
            "  Increasing monotonic stack: pop elements smaller than incoming.\n"
            "  Decreasing monotonic stack: pop elements larger than incoming.\n"
            "  Template (next greater element):\n"
            "    for i from 0 to n-1:\n"
            "      while stack not empty and stack.top() < a[i]:\n"
            "        result[stack.top()] = a[i]; stack.pop()\n"
            "      stack.push(i)\n"
            "  Time: O(n) -- each element pushed and popped at most once.\n"
            "  Problems: next greater/smaller element, largest rectangle in histogram,\n"
            "  trapping rain water, sum of subarray minimums.",
            "monotonic stack", "next greater element", "stack histogram", "monotone stack");

        
        // QUEUE
        
        add("Queue - Definition",
            "A queue is a First-In First-Out (FIFO) data structure.\n"
            "  Operations: enqueue (insert rear), dequeue (remove front), peek front.\n"
            "  Array implementation: use circular array to avoid wasted space.\n"
            "  Linked-list: enqueue at tail, dequeue at head -- both O(1).\n"
            "  Variants: Deque (double-ended), Priority Queue (heap-based), Circular Queue.\n"
            "  Applications: BFS, CPU scheduling, printer spooling, sliding window maximum.",
            "queue", "what is queue", "define queue", "fifo");

        add("Queue - Circular Queue",
            "Circular queue wraps array indices to reuse freed space.\n"
            "  front and rear are indices modulo capacity.\n"
            "  Enqueue: rear = (rear + 1) % capacity; arr[rear] = val; size++.\n"
            "  Dequeue: val = arr[front]; front = (front + 1) % capacity; size--.\n"
            "  Full condition: size == capacity. Empty: size == 0.\n"
            "  All operations: O(1). Space: O(n).\n"
            "  Avoids the O(n) shift required in a naive array queue.",
            "circular queue", "ring buffer", "circular buffer", "round robin queue");

        add("Queue - Deque",
            "A deque (double-ended queue) allows insert and delete at both ends in O(1).\n"
            "  Operations: pushFront, pushBack, popFront, popBack, peekFront, peekBack.\n"
            "  Implemented with doubly linked list or a dynamic circular array.\n"
            "  Applications:\n"
            "    Sliding window maximum: maintain a decreasing deque of indices, O(n) total.\n"
            "    Palindrome checking.\n"
            "    Work-stealing schedulers.\n"
            "    0-1 BFS on graphs with edge weights 0 or 1.",
            "deque", "double ended queue", "sliding window maximum", "deque operations");

        
        // HASHING
        
        add("Hash Table - Definition",
            "A hash table maps keys to values via a hash function h(key) -> index.\n"
            "  Load factor a = n/m (n = stored elements, m = table size).\n"
            "  Good hash functions distribute keys uniformly to minimize collisions.\n"
            "  Common hash for integers: h(k) = k mod m (m should be prime).\n"
            "  String hash (polynomial rolling): h = (c0*p^0 + c1*p^1 + ... ) mod m.\n"
            "  Average case: O(1) insert, delete, search. Worst case: O(n).",
            "hash table", "hash map", "hashing", "hash function", "dictionary");

        add("Hash Table - Collision Resolution",
            "Two main collision resolution strategies:\n"
            "  1. Chaining (Closed Addressing):\n"
            "     Each slot holds a linked list of colliding entries.\n"
            "     Search: O(1 + a) average where a is load factor.\n"
            "     Works well for a > 1.\n"
            "  2. Open Addressing (Closed Hashing):\n"
            "     All entries stored in the table itself. Probe on collision.\n"
            "     Linear probing   : h(k, i) = (h(k) + i) mod m  -- clustering issue.\n"
            "     Quadratic probing: h(k, i) = (h(k) + c1*i + c2*i^2) mod m.\n"
            "     Double hashing   : h(k, i) = (h1(k) + i*h2(k)) mod m  -- best distribution.\n"
            "     Load factor must stay below 0.7 for open addressing.",
            "collision", "chaining", "open addressing", "linear probing", "double hashing", "collision resolution");

        add("Hash Table - Complexity",
            "Hash table time complexities (average / worst):\n"
            "  Insert  : O(1) / O(n)\n"
            "  Search  : O(1) / O(n)\n"
            "  Delete  : O(1) / O(n)\n"
            "  Space   : O(n)\n"
            "  Worst case occurs when all keys collide (bad hash function or adversarial input).\n"
            "  Rehashing: when load factor exceeds threshold, allocate a new table of size 2m\n"
            "  and reinsert all elements. Amortized cost per insert: O(1).",
            "hash complexity", "hash time", "hash table complexity");

       
        // TREES
        
        add("Tree - Definition",
            "A tree is a connected, acyclic undirected graph with n nodes and n-1 edges.\n"
            "  Rooted tree: one node is designated root; every other node has a parent.\n"
            "  Key terms:\n"
            "    Depth of node  : distance from root.\n"
            "    Height of tree : maximum depth among all leaves.\n"
            "    Degree of node : number of children.\n"
            "    Leaf           : node with no children.\n"
            "    Subtree        : a node and all its descendants.\n"
            "  Binary tree: each node has at most 2 children (left and right).",
            "tree", "what is tree", "define tree", "binary tree", "tree definition");

        add("BST - Binary Search Tree",
            "A Binary Search Tree maintains the BST property:\n"
            "  For every node n: left subtree values < n < right subtree values.\n"
            "  Operations:\n"
            "    Search : compare, go left if smaller, right if larger. O(h).\n"
            "    Insert : search for position, attach leaf. O(h).\n"
            "    Delete : three cases:\n"
            "      (a) leaf: remove directly.\n"
            "      (b) one child: replace node with child.\n"
            "      (c) two children: replace with inorder successor (minimum of right subtree),\n"
            "          then delete that successor from right subtree.\n"
            "  h = O(log n) for balanced BST, O(n) worst case (skewed).",
            "bst", "binary search tree", "search tree", "bst insert", "bst delete", "bst search");

        add("BST - Traversals",
            "Tree traversal orders (for a BST, inorder gives sorted output):\n"
            "  Inorder   (Left, Root, Right): visits keys in ascending order.\n"
            "  Preorder  (Root, Left, Right): used for serialization/copying.\n"
            "  Postorder (Left, Right, Root): used for deletion, expression trees.\n"
            "  Level-order (BFS)            : visits level by level using a queue.\n"
            "  All traversals: O(n) time, O(h) space for recursion stack.\n"
            "  Iterative inorder: use an explicit stack, push left spine, process, go right.",
            "inorder", "preorder", "postorder", "tree traversal", "level order", "bfs tree");

        add("AVL Tree",
            "AVL tree is a self-balancing BST where |height(left) - height(right)| <= 1 at every node.\n"
            "  Balance factor = height(left subtree) - height(right subtree).\n"
            "  Rotations to restore balance after insert/delete:\n"
            "    LL rotation (Right rotation)  : single rotation, right-heavy left child.\n"
            "    RR rotation (Left rotation)   : single rotation, left-heavy right child.\n"
            "    LR rotation                   : left rotate left child, then right rotate root.\n"
            "    RL rotation                   : right rotate right child, then left rotate root.\n"
            "  All operations: O(log n) guaranteed.\n"
            "  Faster lookup than Red-Black; more rotations on insert/delete.",
            "avl", "avl tree", "balanced bst", "avl rotation", "self balancing");

        add("Red-Black Tree",
            "A Red-Black Tree is a self-balancing BST with the following properties:\n"
            "  1. Every node is RED or BLACK.\n"
            "  2. Root is BLACK.\n"
            "  3. Every leaf (NIL) is BLACK.\n"
            "  4. RED nodes have only BLACK children (no two reds in a row).\n"
            "  5. Every root-to-leaf path has the same number of BLACK nodes (black-height).\n"
            "  These ensure height <= 2*log2(n+1), so all operations: O(log n).\n"
            "  Fewer rotations than AVL on insert/delete; preferred in practice (C++ std::map).",
            "red black tree", "red-black", "rb tree", "rbt");

        add("Segment Tree",
            "A segment tree answers range queries and supports point/range updates in O(log n).\n"
            "  Build: divide [l,r] into [l,mid] and [mid+1,r] recursively. O(n) build.\n"
            "  Node at index i covers a range; tree stored in 1-indexed array of size 4*n.\n"
            "  Query [ql,qr]: if current range is outside, return identity; if inside, return node;\n"
            "  otherwise recurse on both children and merge. O(log n).\n"
            "  Point update: update leaf, propagate up. O(log n).\n"
            "  Range update with lazy propagation: defer updates, push down on query. O(log n).\n"
            "  Supports: range sum, range min/max, range GCD, range XOR.",
            "segment tree", "segment", "range query", "range sum query", "lazy propagation", "segment tree update");

        add("Fenwick Tree (BIT)",
            "Fenwick Tree (Binary Indexed Tree) supports prefix sum queries and point updates.\n"
            "  Space: O(n). All operations: O(log n).\n"
            "  Key idea: BIT[i] stores sum of a range determined by the lowest set bit of i.\n"
            "  Update index i by delta: while i <= n: BIT[i] += delta; i += i & (-i).\n"
            "  Query prefix sum [1,i]: while i > 0: sum += BIT[i]; i -= i & (-i).\n"
            "  Range query [l,r]: query(r) - query(l-1).\n"
            "  Simpler to implement than segment tree; lower constant factor.\n"
            "  2D BIT: extends naturally to 2D prefix sums.",
            "fenwick tree", "bit", "binary indexed tree", "bit update", "bit query", "fenwick");

        add("Trie (Prefix Tree)",
            "A trie stores strings character by character; each node represents a prefix.\n"
            "  Structure: each node has up to 26 children (for lowercase English) + isEndOfWord flag.\n"
            "  Insert: traverse/create nodes for each character. O(L) where L = string length.\n"
            "  Search: traverse nodes; all characters matched and isEnd = true => found. O(L).\n"
            "  Prefix search: same as search but don't require isEnd. O(L).\n"
            "  Space: O(ALPHABET * n * L) -- can be compressed with ternary search tree or PATRICIA trie.\n"
            "  Applications: autocomplete, spell check, IP routing, word dictionary.",
            "trie", "prefix tree", "autocomplete", "trie insert", "trie search", "suffix trie");

        add("Heap - Binary Heap",
            "A binary heap is a complete binary tree satisfying the heap property.\n"
            "  Max-heap: parent >= children. Min-heap: parent <= children.\n"
            "  Stored in a 1-indexed array: parent(i) = i/2, left(i) = 2i, right(i) = 2i+1.\n"
            "  Operations:\n"
            "    Insert      : append at end, heapify-up (sift up).   O(log n).\n"
            "    Extract-max : swap root with last, remove last, heapify-down. O(log n).\n"
            "    Peek        : return root.  O(1).\n"
            "    Build heap  : Floyd's algorithm -- heapify-down from n/2 to 1. O(n).\n"
            "  Heap sort: build max-heap O(n), then n extractions O(n log n). Total: O(n log n).",
            "heap", "binary heap", "max heap", "min heap", "heapify", "priority queue heap");

        add("Heap Sort",
            "Heap sort algorithm:\n"
            "  Phase 1 (Build Max-Heap): start from index n/2 down to 1, call heapify-down.\n"
            "    Total time: O(n) -- not O(n log n).\n"
            "  Phase 2 (Sort): for i from n down to 2:\n"
            "    swap arr[1] and arr[i] (move max to end)\n"
            "    heapify-down from root in range [1, i-1].\n"
            "  Time: O(n log n) worst, average, best. Space: O(1) in-place.\n"
            "  Not stable. Cache performance worse than quicksort in practice.\n"
            "  Guaranteed O(n log n) unlike quicksort (O(n^2) worst case).",
            "heap sort", "heapsort", "heap sort algorithm", "heap sort complexity");

        
        // SORTING
        
        add("Sorting - Overview",
            "Common sorting algorithms and complexities:\n"
            "  Algorithm      | Best      | Average   | Worst     | Space  | Stable\n"
            "  ---------------|-----------|-----------|-----------|--------|-------\n"
            "  Bubble Sort    | O(n)      | O(n^2)    | O(n^2)    | O(1)   | Yes\n"
            "  Selection Sort | O(n^2)    | O(n^2)    | O(n^2)    | O(1)   | No\n"
            "  Insertion Sort | O(n)      | O(n^2)    | O(n^2)    | O(1)   | Yes\n"
            "  Merge Sort     | O(n lg n) | O(n lg n) | O(n lg n) | O(n)   | Yes\n"
            "  Quick Sort     | O(n lg n) | O(n lg n) | O(n^2)    | O(lg n)| No\n"
            "  Heap Sort      | O(n lg n) | O(n lg n) | O(n lg n) | O(1)   | No\n"
            "  Counting Sort  | O(n+k)    | O(n+k)    | O(n+k)    | O(k)   | Yes\n"
            "  Radix Sort     | O(d(n+k)) | O(d(n+k)) | O(d(n+k)) | O(n+k) | Yes\n"
            "  Tim Sort       | O(n)      | O(n lg n) | O(n lg n) | O(n)   | Yes",
            "sorting", "sort algorithms", "sorting comparison", "sort complexity", "sorting overview");

        add("Merge Sort",
            "Merge Sort is a divide-and-conquer sorting algorithm.\n"
            "  Divide: split array into two halves at midpoint.\n"
            "  Conquer: recursively sort each half.\n"
            "  Combine: merge two sorted halves into one sorted array.\n"
            "  Merge step: compare front elements, copy smaller, advance pointer. O(n).\n"
            "  Recurrence: T(n) = 2T(n/2) + O(n) => T(n) = O(n log n) by Master Theorem.\n"
            "  Space: O(n) auxiliary array. Stable sort.\n"
            "  Preferred for linked lists (no random access needed in merge step).\n"
            "  External sort: merge sort used when data doesn't fit in memory.",
            "merge sort", "mergesort", "merge sort algorithm", "merge sort complexity");

        add("Quick Sort",
            "Quick Sort uses a pivot to partition the array and recursively sort partitions.\n"
            "  Partition (Lomuto scheme):\n"
            "    pivot = arr[high]; i = low - 1\n"
            "    for j from low to high-1:\n"
            "      if arr[j] <= pivot: i++; swap(arr[i], arr[j])\n"
            "    swap(arr[i+1], arr[high]); return i+1\n"
            "  Hoare's partition is more efficient but trickier to implement.\n"
            "  Pivot choice: last element, first, random, or median-of-three.\n"
            "  Time: O(n log n) average, O(n^2) worst (sorted array with bad pivot).\n"
            "  Space: O(log n) recursion stack average.\n"
            "  In practice fastest due to cache efficiency and small constants.",
            "quick sort", "quicksort", "quick sort algorithm", "pivot", "partition", "lomuto", "hoare");

        add("Counting Sort",
            "Counting Sort sorts integers in range [0, k] in O(n + k) time.\n"
            "  Steps:\n"
            "    1. Create count array of size k+1, initialize to 0.\n"
            "    2. Count occurrences: count[a[i]]++ for each element.\n"
            "    3. Prefix sum: count[i] += count[i-1] (cumulative counts).\n"
            "    4. Build output: place a[i] at count[a[i]]-1; decrement count[a[i]].\n"
            "  Stable. Space: O(n + k).\n"
            "  Efficient when k = O(n). Impractical for large ranges or floating-point data.",
            "counting sort", "count sort", "counting sort algorithm");

        add("Radix Sort",
            "Radix Sort sorts integers digit by digit from least significant to most significant.\n"
            "  Uses a stable sort (typically counting sort) as a subroutine.\n"
            "  d = number of digits. b = base (10 or 256).\n"
            "  Time: O(d * (n + b)). Space: O(n + b).\n"
            "  For n integers each with at most d digits in base b:\n"
            "    if b = O(n) and d = O(1), then radix sort is O(n).\n"
            "  LSD (Least Significant Digit): process from right, stable output.\n"
            "  MSD: process from left, recursive like quicksort.",
            "radix sort", "radix", "lsd sort", "msd sort", "radix sort algorithm");

        
        // SEARCHING
      
        add("Binary Search",
            "Binary Search finds a target in a SORTED array in O(log n) time.\n"
            "  Algorithm:\n"
            "    low = 0, high = n - 1\n"
            "    while low <= high:\n"
            "      mid = low + (high - low) / 2  // avoid integer overflow\n"
            "      if arr[mid] == target: return mid\n"
            "      if arr[mid] < target:  low = mid + 1\n"
            "      else:                  high = mid - 1\n"
            "    return -1\n"
            "  Variants:\n"
            "    Lower bound: first position where arr[i] >= target.\n"
            "    Upper bound: first position where arr[i] > target.\n"
            "  Binary search on answer: apply when answer is monotone (feasibility function).",
            "binary search", "binary search algorithm", "lower bound", "upper bound", "search sorted");

        add("Linear Search",
            "Linear Search scans each element from left to right looking for the target.\n"
            "  Time: O(n) worst and average. O(1) best (first element).\n"
            "  Space: O(1).\n"
            "  Works on unsorted arrays. Only viable choice when array is unsorted or small.\n"
            "  Sentinel optimization: place target at end to eliminate bounds check in loop,\n"
            "  reducing comparisons by half in practice.",
            "linear search", "sequential search");

       
        // GRAPHS
       
        add("Graph - Definition",
            "A graph G = (V, E) consists of a set of vertices V and edges E.\n"
            "  Types:\n"
            "    Directed (digraph) : edges have direction. (u,v) != (v,u).\n"
            "    Undirected         : edges are bidirectional.\n"
            "    Weighted           : each edge has a numerical weight.\n"
            "    DAG                : directed acyclic graph.\n"
            "  Representations:\n"
            "    Adjacency matrix : O(V^2) space. O(1) edge lookup. Good for dense graphs.\n"
            "    Adjacency list   : O(V+E) space. Good for sparse graphs (most real-world).\n"
            "    Edge list        : O(E) space. Used in Kruskal's algorithm.",
            "graph", "what is graph", "define graph", "directed graph", "undirected graph", "weighted graph");

        add("BFS - Breadth First Search",
            "BFS explores all vertices at the current depth before moving deeper.\n"
            "  Algorithm:\n"
            "    Enqueue source, mark visited.\n"
            "    while queue not empty:\n"
            "      u = dequeue\n"
            "      for each neighbor v of u:\n"
            "        if not visited[v]: mark visited, enqueue v\n"
            "  Time: O(V + E). Space: O(V) for visited array and queue.\n"
            "  Properties:\n"
            "    Finds shortest path in unweighted graphs.\n"
            "    BFS tree edges form the shortest-path tree.\n"
            "    Distance d[v] = number of edges from source to v.\n"
            "  Applications: shortest path, level-order traversal, bipartite check.",
            "bfs", "breadth first search", "breadth first", "level order traversal");

        add("DFS - Depth First Search",
            "DFS explores as deep as possible before backtracking.\n"
            "  Recursive algorithm:\n"
            "    dfs(u): mark visited[u] = true\n"
            "      for each neighbor v of u:\n"
            "        if not visited[v]: dfs(v)\n"
            "  Iterative: use explicit stack instead of recursion.\n"
            "  Time: O(V + E). Space: O(V).\n"
            "  DFS timestamps: discovery time d[u] and finish time f[u].\n"
            "  Edge classification: tree, back, forward, cross edges (for directed graphs).\n"
            "  Applications: topological sort, cycle detection, SCC, finding bridges/articulation points.",
            "dfs", "depth first search", "depth first");

        add("Dijkstra's Algorithm",
            "Dijkstra's finds the shortest path from a source to all vertices (non-negative weights).\n"
            "  Algorithm (with min-heap / priority queue):\n"
            "    dist[source] = 0; dist[all others] = infinity.\n"
            "    Push (0, source) into min-heap.\n"
            "    while heap not empty:\n"
            "      (d, u) = extract-min\n"
            "      if d > dist[u]: skip (stale entry)\n"
            "      for each edge (u,v,w):\n"
            "        if dist[u] + w < dist[v]: dist[v] = dist[u] + w; push (dist[v], v)\n"
            "  Time: O((V + E) log V) with binary heap. O(E + V log V) with Fibonacci heap.\n"
            "  Does NOT work with negative edge weights (use Bellman-Ford instead).",
            "dijkstra", "shortest path", "dijkstra algorithm", "single source shortest path");

        add("Bellman-Ford Algorithm",
            "Bellman-Ford computes shortest paths from source, handles negative weights.\n"
            "  Algorithm:\n"
            "    dist[source] = 0; dist[all others] = infinity.\n"
            "    Repeat V-1 times:\n"
            "      for each edge (u, v, w):\n"
            "        if dist[u] + w < dist[v]: dist[v] = dist[u] + w\n"
            "    Negative cycle detection: run one more relaxation round.\n"
            "      If any dist[v] decreases, a negative cycle is reachable.\n"
            "  Time: O(V * E). Space: O(V).\n"
            "  Slower than Dijkstra but handles negative edges.",
            "bellman ford", "bellman-ford", "negative cycle", "negative weight", "bellman ford algorithm");

        add("Floyd-Warshall Algorithm",
            "Floyd-Warshall computes all-pairs shortest paths.\n"
            "  Algorithm:\n"
            "    Initialize dist[i][j] = weight of edge i->j (or INF if no edge, 0 if i==j).\n"
            "    for k from 0 to V-1:\n"
            "      for i from 0 to V-1:\n"
            "        for j from 0 to V-1:\n"
            "          dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])\n"
            "  Key idea: k is the intermediate vertex. Try routing through k.\n"
            "  Time: O(V^3). Space: O(V^2).\n"
            "  Detects negative cycles: if dist[i][i] < 0 after algorithm.\n"
            "  Handles negative edges (not negative cycles).",
            "floyd warshall", "all pairs shortest path", "floyd", "apsp");

        add("Topological Sort",
            "Topological sort orders vertices of a DAG so every edge u->v has u before v.\n"
            "  Only valid for DAGs (directed acyclic graphs).\n"
            "  Kahn's Algorithm (BFS-based):\n"
            "    Compute in-degree for all vertices.\n"
            "    Enqueue all vertices with in-degree 0.\n"
            "    while queue not empty: dequeue u, add to result,\n"
            "      for each neighbor v: in-degree[v]--; if 0, enqueue v.\n"
            "    If result.size != V, graph has a cycle.\n"
            "  DFS-based: run DFS; on finish push to stack; reverse stack = topo order.\n"
            "  Time: O(V + E). Applications: build systems, course scheduling, dependency resolution.",
            "topological sort", "topological order", "topo sort", "kahn algorithm", "dag sort");

        add("Minimum Spanning Tree - Kruskal",
            "Kruskal's algorithm builds MST by greedily adding cheapest edges.\n"
            "  Algorithm:\n"
            "    Sort all edges by weight. O(E log E).\n"
            "    For each edge (u, v, w) in sorted order:\n"
            "      if u and v are in different components (use Union-Find):\n"
            "        add edge to MST, union their components.\n"
            "    Stop when V-1 edges added.\n"
            "  Time: O(E log E) dominated by sorting. Union-Find: O(E * alpha(V)) near O(1).\n"
            "  Uses Union-Find (DSU) for cycle detection. Better for sparse graphs.",
            "kruskal", "kruskal algorithm", "minimum spanning tree", "mst", "spanning tree");

        add("Minimum Spanning Tree - Prim",
            "Prim's algorithm builds MST by greedily expanding from a start vertex.\n"
            "  Algorithm (with min-heap):\n"
            "    key[source] = 0; key[all others] = infinity.\n"
            "    Push (0, source) into min-heap.\n"
            "    while heap not empty:\n"
            "      (w, u) = extract-min; mark u as in MST.\n"
            "      for each edge (u, v, weight):\n"
            "        if v not in MST and weight < key[v]:\n"
            "          key[v] = weight; push (key[v], v); parent[v] = u.\n"
            "  Time: O((V + E) log V) with binary heap. O(E + V log V) with Fibonacci heap.\n"
            "  Better for dense graphs. Both Prim and Kruskal give same MST weight.",
            "prim", "prim algorithm", "prim mst");

        add("Union Find - DSU",
            "Union-Find (Disjoint Set Union) maintains a partition of elements into disjoint sets.\n"
            "  Operations: Find(x) returns root/representative; Union(x, y) merges sets.\n"
            "  Naive: O(n) per operation.\n"
            "  Optimization 1 -- Union by Rank: attach smaller tree under taller tree.\n"
            "  Optimization 2 -- Path Compression: flatten the tree during Find.\n"
            "    Find(x): if parent[x] != x: parent[x] = Find(parent[x]); return parent[x].\n"
            "  With both optimizations: amortized O(alpha(n)) per operation (inverse Ackermann).\n"
            "  Applications: Kruskal's MST, cycle detection, connected components, image segmentation.",
            "union find", "dsu", "disjoint set", "union by rank", "path compression");

        add("Graph - Strongly Connected Components",
            "A Strongly Connected Component (SCC) is a maximal set of vertices where\n"
            "  every vertex is reachable from every other vertex.\n"
            "  Kosaraju's Algorithm:\n"
            "    1. Run DFS on original graph, push vertices to stack in finish order.\n"
            "    2. Transpose (reverse) the graph.\n"
            "    3. Pop from stack, run DFS on transposed graph; each DFS tree is one SCC.\n"
            "  Tarjan's Algorithm: single DFS pass using discovery times and low values.\n"
            "    low[u] = min discovery time reachable from subtree of u.\n"
            "    Identify SCC root: low[u] == disc[u]; pop stack until u is popped.\n"
            "  Both: O(V + E) time.",
            "scc", "strongly connected", "kosaraju", "tarjan scc", "strongly connected components");

        add("Graph - Bridges and Articulation Points",
            "Bridge: an edge whose removal increases the number of connected components.\n"
            "  Articulation Point (cut vertex): a vertex whose removal disconnects the graph.\n"
            "  Tarjan's algorithm finds both in O(V + E):\n"
            "    Maintain disc[u] (discovery time) and low[u] (lowest disc reachable via subtree).\n"
            "    Bridge condition: low[v] > disc[u] for edge (u, v).\n"
            "    Articulation point conditions:\n"
            "      (a) u is root with 2+ children.\n"
            "      (b) u is non-root and low[v] >= disc[u] for some child v.\n"
            "  Applications: network reliability, finding critical connections.",
            "bridge", "articulation point", "cut vertex", "critical edge", "tarjan bridge");

       
        // DYNAMIC PROGRAMMING
        
        add("Dynamic Programming - Introduction",
            "Dynamic Programming (DP) solves problems by breaking them into overlapping subproblems\n"
            "  and storing results to avoid recomputation (memoization / tabulation).\n"
            "  Two conditions for DP:\n"
            "    1. Optimal Substructure: optimal solution built from optimal sub-solutions.\n"
            "    2. Overlapping Subproblems: same subproblems solved multiple times in recursion.\n"
            "  Approaches:\n"
            "    Top-down (memoization): recursive + cache results in a table.\n"
            "    Bottom-up (tabulation): fill table iteratively from base cases.\n"
            "  Key step: define the STATE and the RECURRENCE RELATION clearly.",
            "dynamic programming", "dp", "what is dp", "what is dynamic programming", "memoization", "tabulation");

        add("DP - Longest Common Subsequence",
            "LCS finds the longest subsequence common to two strings (not necessarily contiguous).\n"
            "  State: dp[i][j] = LCS length of s1[0..i-1] and s2[0..j-1].\n"
            "  Recurrence:\n"
            "    if s1[i-1] == s2[j-1]: dp[i][j] = 1 + dp[i-1][j-1]\n"
            "    else:                  dp[i][j] = max(dp[i-1][j], dp[i][j-1])\n"
            "  Base: dp[0][j] = dp[i][0] = 0.\n"
            "  Time: O(m*n). Space: O(m*n) or O(min(m,n)) with rolling array.\n"
            "  LCS length != edit distance. To reconstruct: trace back through dp table.",
            "lcs", "longest common subsequence", "lcs dp");

        add("DP - Longest Increasing Subsequence",
            "LIS finds the longest strictly increasing subsequence in an array.\n"
            "  DP approach: dp[i] = LIS ending at index i.\n"
            "    dp[i] = 1 + max(dp[j]) for all j < i where arr[j] < arr[i].\n"
            "    Time: O(n^2). Space: O(n).\n"
            "  Optimal O(n log n) approach using patience sorting:\n"
            "    Maintain array 'tails' where tails[i] is smallest tail of IS of length i+1.\n"
            "    For each element, binary search in tails; replace or extend.\n"
            "  The length of 'tails' array at end is the LIS length.",
            "lis", "longest increasing subsequence", "lis dp", "patience sorting");

        add("DP - 0/1 Knapsack",
            "0/1 Knapsack: given n items with weights and values, maximize value with capacity W.\n"
            "  State: dp[i][w] = max value using first i items with capacity w.\n"
            "  Recurrence:\n"
            "    if weight[i] > w: dp[i][w] = dp[i-1][w]  (cannot include item i)\n"
            "    else: dp[i][w] = max(dp[i-1][w], value[i] + dp[i-1][w - weight[i]])\n"
            "  Base: dp[0][w] = 0 for all w.\n"
            "  Time: O(n*W). Space: O(n*W) or O(W) with rolling array.\n"
            "  This is pseudo-polynomial (W must be reasonable integer).",
            "knapsack", "0/1 knapsack", "01 knapsack", "knapsack problem", "dp knapsack");

        add("DP - Matrix Chain Multiplication",
            "Given matrices A1*A2*...*An, find the parenthesization that minimizes scalar multiplications.\n"
            "  State: dp[i][j] = min cost to multiply matrices i through j.\n"
            "  Recurrence:\n"
            "    dp[i][j] = min over k from i to j-1 of:\n"
            "      dp[i][k] + dp[k+1][j] + p[i-1]*p[k]*p[j]\n"
            "    where p[i-1]*p[i] is dimension of matrix i.\n"
            "  Base: dp[i][i] = 0 (single matrix, no cost).\n"
            "  Time: O(n^3). Space: O(n^2).\n"
            "  Fill by chain length, not row by row.",
            "matrix chain", "matrix multiplication", "mcm", "chain multiplication");

        add("DP - Coin Change",
            "Coin Change: given coin denominations, find minimum coins to make amount n.\n"
            "  State: dp[i] = minimum coins to make amount i.\n"
            "  Recurrence: dp[i] = 1 + min(dp[i - coin]) for each coin <= i.\n"
            "  Base: dp[0] = 0. Initialize dp[1..n] = infinity.\n"
            "  Time: O(n * coins). Space: O(n).\n"
            "  Coin Change 2 (number of ways):\n"
            "    dp[i] += dp[i - coin] for each coin.\n"
            "    Iterate coins in outer loop to avoid counting permutations.",
            "coin change", "dp coin", "minimum coins", "coin problem");

        add("DP - Edit Distance",
            "Edit Distance (Levenshtein) finds minimum operations (insert, delete, replace)\n"
            "  to convert string s1 to string s2.\n"
            "  State: dp[i][j] = edit distance between s1[0..i-1] and s2[0..j-1].\n"
            "  Recurrence:\n"
            "    if s1[i-1] == s2[j-1]: dp[i][j] = dp[i-1][j-1]\n"
            "    else: dp[i][j] = 1 + min(dp[i-1][j],    // delete from s1\n"
            "                             dp[i][j-1],    // insert into s1\n"
            "                             dp[i-1][j-1])  // replace\n"
            "  Base: dp[i][0] = i, dp[0][j] = j.\n"
            "  Time: O(m*n). Space: O(m*n) or O(min(m,n)) with two rows.",
            "edit distance", "levenshtein", "string distance", "dp edit");

        add("DP - Longest Palindromic Subsequence",
            "LPS finds the longest palindromic subsequence in a string.\n"
            "  Observation: LPS(s) = LCS(s, reverse(s)).\n"
            "  Direct DP:\n"
            "    State: dp[i][j] = LPS of s[i..j].\n"
            "    Recurrence:\n"
            "      if s[i] == s[j]: dp[i][j] = 2 + dp[i+1][j-1]\n"
            "      else:            dp[i][j] = max(dp[i+1][j], dp[i][j-1])\n"
            "    Base: dp[i][i] = 1.\n"
            "    Fill by increasing length of substring.\n"
            "  Time: O(n^2). Space: O(n^2).",
            "longest palindromic subsequence", "lps", "palindromic subsequence");

        
        // GREEDY
       
        add("Greedy - Introduction",
            "Greedy algorithms make the locally optimal choice at each step,\n"
            "  hoping to reach the global optimum.\n"
            "  Not always optimal; requires proof of greedy choice property and optimal substructure.\n"
            "  Greedy works for: activity selection, fractional knapsack, Huffman coding,\n"
            "  Dijkstra, Prim, Kruskal, job scheduling.\n"
            "  Greedy fails for: 0/1 knapsack, shortest path with negative edges.\n"
            "  Proving greedy: exchange argument -- show swapping any non-greedy choice\n"
            "  with the greedy choice does not worsen the solution.",
            "greedy", "greedy algorithm", "what is greedy");

        add("Greedy - Activity Selection",
            "Activity Selection: select maximum non-overlapping activities.\n"
            "  Greedy choice: always select the activity that finishes earliest.\n"
            "  Algorithm:\n"
            "    Sort activities by finish time.\n"
            "    Select first activity. For each remaining activity:\n"
            "      if start time >= finish time of last selected: select it.\n"
            "  Time: O(n log n) for sort + O(n) scan = O(n log n).\n"
            "  Proof: exchange argument -- replacing any selected activity with the\n"
            "  earliest-finishing one never reduces the count.",
            "activity selection", "interval scheduling", "greedy activity");

        add("Greedy - Huffman Coding",
            "Huffman Coding assigns shorter codes to more frequent characters.\n"
            "  Algorithm:\n"
            "    Build a min-heap of (frequency, character) pairs.\n"
            "    while heap has more than one node:\n"
            "      Extract two minimum-frequency nodes x, y.\n"
            "      Create internal node with frequency x.freq + y.freq.\n"
            "      Insert internal node back into heap.\n"
            "    The final node is the root of the Huffman tree.\n"
            "    Left edge = 0, right edge = 1. Code = path from root to leaf.\n"
            "  Time: O(n log n). Produces optimal prefix-free binary code.\n"
            "  Used in DEFLATE (zip/gzip), JPEG, MP3.",
            "huffman", "huffman coding", "prefix code", "huffman tree");

       
        // STRING ALGORITHMS
        
        add("KMP Algorithm",
            "Knuth-Morris-Pratt (KMP) finds all occurrences of pattern P in text T in O(n+m).\n"
            "  Key insight: preprocess pattern to build failure function (partial match table).\n"
            "  Failure function f[i] = length of longest proper prefix of P[0..i] that is also a suffix.\n"
            "  Build failure function: O(m) using two pointers.\n"
            "  Search: pointer i over T, pointer j over P.\n"
            "    On mismatch: j = f[j-1] (don't reset to 0, reuse matched prefix).\n"
            "    On match: increment both. If j == m: found occurrence at i - m + 1; j = f[j-1].\n"
            "  Time: O(n + m). Space: O(m) for failure function.",
            "kmp", "knuth morris pratt", "pattern matching", "string matching", "kmp algorithm");

        add("Rabin-Karp Algorithm",
            "Rabin-Karp uses rolling hash to find pattern P in text T.\n"
            "  Hash pattern and first m characters of text. Slide window, update hash in O(1).\n"
            "  Rolling hash: remove leftmost char, add rightmost char.\n"
            "  new_hash = (old_hash - arr[i]*base^(m-1)) * base + arr[i+m]\n"
            "  On hash match: verify character by character (to handle collisions).\n"
            "  Average time: O(n + m). Worst case: O(n*m) if many spurious hash matches.\n"
            "  Advantage over KMP: easily extends to 2D pattern matching and multiple patterns.",
            "rabin karp", "rolling hash", "rabin-karp", "hash pattern matching");

        add("Z-Algorithm",
            "Z-algorithm computes Z-array: Z[i] = length of longest substring starting at i\n"
            "  that is also a prefix of the string S.\n"
            "  Build Z-array in O(n) using a Z-box [l, r] (rightmost Z-box seen so far).\n"
            "  Pattern search: construct S = P + '$' + T. Positions where Z[i] == |P| are matches.\n"
            "  Time: O(n + m). Space: O(n + m).\n"
            "  Z[0] is undefined (or set to string length by convention).",
            "z algorithm", "z array", "z function");

        add("Manacher's Algorithm",
            "Manacher's finds all palindromic substrings in O(n) time.\n"
            "  Transform string: insert '#' between characters and at boundaries.\n"
            "  Example: 'abc' -> '#a#b#c#'\n"
            "  Maintain center c and right boundary r of the rightmost palindrome.\n"
            "  For each i: use mirror position i' = 2c - i to initialize P[i], then expand.\n"
            "  P[i] = radius of palindrome centered at i in transformed string.\n"
            "  Actual palindrome length = P[i] - 1 (in original string).\n"
            "  Time: O(n). Each character expanded at most once amortized.",
            "manacher", "palindrome substring", "longest palindromic substring", "manacher algorithm");

        
        // ADVANCED / MISC
       
        add("Divide and Conquer",
            "Divide and Conquer: split problem into subproblems, solve recursively, combine.\n"
            "  Three steps: Divide, Conquer (recurse), Combine.\n"
            "  Recurrence analysis via Master Theorem:\n"
            "    T(n) = aT(n/b) + f(n)\n"
            "    Case 1: f(n) = O(n^c) where c < log_b(a) => T(n) = O(n^log_b(a))\n"
            "    Case 2: f(n) = O(n^c) where c = log_b(a) => T(n) = O(n^c * log n)\n"
            "    Case 3: f(n) = O(n^c) where c > log_b(a) => T(n) = O(f(n))\n"
            "  Examples: merge sort (T=2T(n/2)+O(n)), binary search (T=T(n/2)+O(1)),\n"
            "  Strassen's matrix multiply (T=7T(n/2)+O(n^2) => O(n^2.81)).",
            "divide and conquer", "master theorem", "recurrence", "divide conquer");

        add("Bit Manipulation",
            "Common bit manipulation tricks:\n"
            "  Check bit k   : (n >> k) & 1\n"
            "  Set bit k     : n | (1 << k)\n"
            "  Clear bit k   : n & ~(1 << k)\n"
            "  Toggle bit k  : n ^ (1 << k)\n"
            "  Check power 2 : n & (n-1) == 0 (and n > 0)\n"
            "  Lowest set bit: n & (-n)\n"
            "  Clear lowest  : n & (n-1)\n"
            "  Count set bits: Brian Kernighan -- while n: n &= n-1; count++.  O(set bits).\n"
            "  XOR tricks    : a^a = 0; a^0 = a; XOR of all to find single unique element.\n"
            "  Swap w/o temp : a^=b; b^=a; a^=b.",
            "bit manipulation", "bitwise", "bit tricks", "bit operations", "xor tricks");

        add("Recursion and Backtracking",
            "Backtracking systematically searches for solutions by building candidates incrementally\n"
            "  and abandoning (pruning) candidates that cannot lead to a valid solution.\n"
            "  Template:\n"
            "    backtrack(state):\n"
            "      if is_solution(state): record/return\n"
            "      for each choice in candidates(state):\n"
            "        if is_valid(choice):\n"
            "          apply(choice)\n"
            "          backtrack(state)\n"
            "          undo(choice)  // crucial\n"
            "  Time: typically O(b^d) where b = branching factor, d = depth.\n"
            "  Applications: N-Queens, Sudoku, permutations, combinations, subset sum,\n"
            "  graph coloring, word search in grid, maze solving.",
            "backtracking", "recursion backtracking", "n queens", "backtrack template");

        add("Two Pointers Technique",
            "Two pointers use two indices to scan an array, reducing O(n^2) to O(n).\n"
            "  Same direction: both start at left, one moves faster (sliding window variant).\n"
            "  Opposite direction: one at start, one at end; move based on condition.\n"
            "  Examples:\n"
            "    Two-sum in sorted array: left=0, right=n-1. If sum<target: left++; if >target: right--.\n"
            "    Three-sum: fix one element, two-pointer for remaining pair. O(n^2).\n"
            "    Remove duplicates in-place: slow pointer tracks write position.\n"
            "    Trapping rain water: track max from left and right.\n"
            "  Works when array is sorted or a monotone property can be exploited.",
            "two pointers", "two pointer", "opposite pointers");

        add("Amortized Analysis",
            "Amortized analysis determines average cost per operation over a sequence of n operations.\n"
            "  Methods:\n"
            "    Aggregate method: total cost T(n) for n ops; amortized = T(n)/n.\n"
            "    Accounting method: assign credits to operations; cheap ops bank credits for future.\n"
            "    Potential method: define potential function phi; amortized cost = actual + delta_phi.\n"
            "  Examples:\n"
            "    Dynamic array doubling: n pushes cost O(n) total; amortized O(1) per push.\n"
            "    Binary counter increments: n increments flip O(n) bits total; O(1) amortized.\n"
            "    Union-Find with path compression: O(alpha(n)) amortized.\n"
            "    Splay tree operations: O(log n) amortized.",
            "amortized analysis", "amortized", "amortized complexity");

        add("Space and Time Complexity - Big O",
            "Asymptotic notation describes algorithm performance as input grows.\n"
            "  Big-O O(f): upper bound. Algorithm runs in AT MOST f(n) time (worst case).\n"
            "  Big-Omega O(f): lower bound. Algorithm runs in AT LEAST f(n) time (best case).\n"
            "  Big-Theta T(f): tight bound. Algorithm runs in EXACTLY f(n) time (same order).\n"
            "  Common complexities (fastest to slowest):\n"
            "    O(1) < O(log n) < O(n) < O(n log n) < O(n^2) < O(n^3) < O(2^n) < O(n!)\n"
            "  Space complexity: auxiliary space used by algorithm, excluding input.\n"
            "  In-place: O(1) extra space. Examples: insertion sort, quicksort in-place.\n"
            "  Recursion stack space: O(depth) -- often O(log n) or O(n).",
            "big o", "complexity", "time complexity", "space complexity", "asymptotic", "notation");

        add("Sparse Table",
            "Sparse Table answers range minimum (or maximum) queries in O(1) after O(n log n) build.\n"
            "  Preprocessing: sparse[i][j] = minimum of subarray starting at i with length 2^j.\n"
            "  Build: sparse[i][0] = arr[i].\n"
            "    sparse[i][j] = min(sparse[i][j-1], sparse[i + 2^(j-1)][j-1]).\n"
            "  Query RMQ(l, r):\n"
            "    k = floor(log2(r - l + 1))\n"
            "    return min(sparse[l][k], sparse[r - 2^k + 1][k])\n"
            "  Works because min is an idempotent operation (overlapping ranges are fine).\n"
            "  Does NOT support updates. Better than segment tree when queries >> updates.",
            "sparse table", "range minimum query", "rmq", "sparse table query");
    }
};
