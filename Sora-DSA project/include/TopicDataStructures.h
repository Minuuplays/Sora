#pragma once
#include "SoraString.h"
#include <cstdio>
#include <cstring>
#include <strings.h>



// 1) LINKED LIST  

struct TopicNode {
    SoraString topic;
    TopicNode* next;
    TopicNode(const SoraString& t) : topic(t), next(nullptr) {}
};

class TopicLinkedList {
private:
    TopicNode* head;
    TopicNode* tail;
    int count;

public:
    TopicLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~TopicLinkedList() {
        TopicNode* cur = head;
        while (cur) {
            TopicNode* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }

    
    void append(const SoraString& topic) {
        TopicNode* n = new TopicNode(topic);
        if (!tail) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }

    
    void appendIfNewLast(const SoraString& topic) {
        if (tail && tail->topic == topic) return;
        append(topic);
    }

    int size() const { return count; }
    bool empty() const { return count == 0; }
    TopicNode* getHead() const { return head; }

    
    void printLog() const {
        if (!head) {
            printf("  No topics explored yet in this Tutor session.\n");
            return;
        }
        int idx = 1;
        TopicNode* cur = head;
        while (cur) {
            printf("  %2d. %s\n", idx++, cur->topic.c_str());
            cur = cur->next;
        }
    }
};



// 2) TREE  

struct BSTNode {
    SoraString key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(const SoraString& k) : key(k), left(nullptr), right(nullptr) {}
};

class TopicBST {
private:
    BSTNode* root;
    int      nodeCount;

    BSTNode* insert(BSTNode* node, const SoraString& key, bool& inserted) {
        if (!node) { inserted = true; return new BSTNode(key); }
        if (key == node->key) { inserted = false; return node; }

        
        if (lessThanCI(key, node->key))
            node->left = insert(node->left, key, inserted);
        else
            node->right = insert(node->right, key, inserted);
        return node;
    }

    bool search(BSTNode* node, const SoraString& key) const {
        if (!node) return false;
        if (key == node->key) return true;
        if (lessThanCI(key, node->key)) return search(node->left, key);
        return search(node->right, key);
    }

    // In-order traversal 

    void inorder(BSTNode* node, int& idx) const {
        if (!node) return;
        inorder(node->left, idx);
        printf("  %2d. %s\n", ++idx, node->key.c_str());
        inorder(node->right, idx);
    }

    void destroy(BSTNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    static bool lessThanCI(const SoraString& a, const SoraString& b) {
        return strcasecmp(a.c_str(), b.c_str()) < 0;
    }

public:
    TopicBST() : root(nullptr), nodeCount(0) {}
    ~TopicBST() { destroy(root); }

   
    bool insertTopic(const SoraString& key) {
        bool inserted = false;
        root = insert(root, key, inserted);
        if (inserted) nodeCount++;
        return inserted;
    }

    
    bool hasTopic(const SoraString& key) const {
        return search(root, key);
    }

    int size() const { return nodeCount; }
    bool empty() const { return nodeCount == 0; }

   
    void printSorted() const {
        if (!root) {
            printf("  No topics explored yet in this Tutor session.\n");
            return;
        }
        int idx = 0;
        inorder(root, idx);
    }
};



// 3) GRAPH 

class TopicGraph {
private:
    static const int MAX_NODES = 80;
    static const int MAX_EDGES = 12; 

    SoraString names[MAX_NODES];
    SoraString adj[MAX_NODES][MAX_EDGES];
    int        adjCount[MAX_NODES];
    int        nodeCount;

    int findOrAddNode(const SoraString& name) {
        for (int i = 0; i < nodeCount; i++)
            if (names[i] == name) return i;
        if (nodeCount >= MAX_NODES) return -1;
        names[nodeCount] = name;
        adjCount[nodeCount] = 0;
        return nodeCount++;
    }

    void link(const char* a, const char* b) {
        int ia = findOrAddNode(SoraString(a));
        int ib = findOrAddNode(SoraString(b));
        if (ia < 0 || ib < 0) return;
        if (adjCount[ia] < MAX_EDGES) adj[ia][adjCount[ia]++] = SoraString(b);
        if (adjCount[ib] < MAX_EDGES) adj[ib][adjCount[ib]++] = SoraString(a);
    }

    int findNode(const SoraString& name) const {
        for (int i = 0; i < nodeCount; i++)
            if (names[i] == name) return i;
        return -1;
    }

public:
    TopicGraph() : nodeCount(0) {
        
        link("array", "linked list");
        link("array", "two pointers");
        link("array", "sliding window");

        link("linked list", "stack");
        link("linked list", "queue");

        link("stack", "queue");
        link("stack", "monotonic stack");

        link("tree", "bst");
        link("tree", "avl tree");
        link("tree", "heap");
        link("tree", "trie");
        link("tree", "segment tree");
        link("tree", "graph");

        link("bst", "avl tree");
        link("bst", "red-black tree");

        link("heap", "heap sort");
        link("heap", "priority queue");

        link("graph", "bfs");
        link("graph", "dfs");
        link("graph", "dijkstra");
        link("graph", "minimum spanning tree");
        link("graph", "union find");
        link("graph", "topological sort");

        link("bfs", "dfs");
        link("dijkstra", "bellman-ford");
        link("dijkstra", "floyd-warshall");
        link("minimum spanning tree", "union find");

        link("sorting", "merge sort");
        link("sorting", "quick sort");
        link("sorting", "heap sort");
        link("merge sort", "divide and conquer");
        link("quick sort", "divide and conquer");

        link("binary search", "two pointers");
        link("dynamic programming", "recursion");
        link("dynamic programming", "greedy");
        link("recursion", "backtracking");

        link("hash table", "array");
        link("hash table", "string matching");

        link("string matching", "kmp");
        link("string matching", "z-algorithm");
    }

    
    int relatedTopics(const SoraString& topic, SoraString outNames[], int maxOut) const {
        int start = findNode(topic.toLower());
        if (start < 0) return 0;

        bool visited[MAX_NODES];
        for (int i = 0; i < MAX_NODES; i++) visited[i] = false;

        int queue[MAX_NODES];
        int qh = 0, qt = 0;
        queue[qt++] = start;
        visited[start] = true;

        int written = 0;
        while (qh < qt && written < maxOut) {
            int cur = queue[qh++];
            for (int e = 0; e < adjCount[cur]; e++) {
                int nb = findNode(adj[cur][e]);
                if (nb < 0 || visited[nb]) continue;
                visited[nb] = true;
                if (cur != start || true) { 
                    if (written < maxOut) outNames[written++] = names[nb];
                }
                queue[qt++] = nb;
            }
        }
        return written;
    }

    bool hasTopic(const SoraString& topic) const {
        return findNode(topic.toLower()) >= 0;
    }

    int size() const { return nodeCount; }
};
