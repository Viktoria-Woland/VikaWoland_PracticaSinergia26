#include <gtest/gtest.h>
#include <queue>
#include <vector>
#include <algorithm>

class Queue {
    std::queue<int> data;
public:
    void push(int v) { data.push(v); }
    int pop() { int v = data.front(); data.pop(); return v; }
};

class Heap {
    std::vector<int> data;
public:
    void push(int v) { data.push_back(v); std::push_heap(data.begin(), data.end()); }
    int pop() { std::pop_heap(data.begin(), data.end()); int v = data.back(); data.pop_back(); return v; }
};

class BinaryTree {
    struct Node { int val; Node* l; Node* r; Node(int v): val(v), l(nullptr), r(nullptr) {} };
    Node* root = nullptr;
    void insert(Node*& n, int v) { if(!n) { n = new Node(v); return; } if(v < n->val) insert(n->l, v); else insert(n->r, v); }
    bool find(Node* n, int v) const { if(!n) return false; if(n->val == v) return true; return v < n->val ? find(n->l, v) : find(n->r, v); }
    int popMin(Node*& n) {
        if(!n) return -1;
        if(!n->l) { int v = n->val; Node* tmp = n->r; delete n; n = tmp; return v; }
        return popMin(n->l);
    }
public:
    void push(int v) { insert(root, v); }
    int pop() { return popMin(root); }
    bool search(int v) const { return find(root, v); }
};

TEST(QueueTest, PushPop) {
    Queue q;
    q.push(1); q.push(2);
    EXPECT_EQ(q.pop(), 1);
    EXPECT_EQ(q.pop(), 2);
}

TEST(HeapTest, PushPop) {
    Heap h;
    h.push(3); h.push(1); h.push(2);
    EXPECT_EQ(h.pop(), 3);
    EXPECT_EQ(h.pop(), 2);
    EXPECT_EQ(h.pop(), 1);
}

TEST(BinaryTreeTest, PushSearch) {
    BinaryTree t;
    t.push(5); t.push(3); t.push(7);
    EXPECT_TRUE(t.search(3));
    EXPECT_TRUE(t.search(7));
    EXPECT_FALSE(t.search(4));
}

TEST(BinaryTreeTest, Pop) {
    BinaryTree t;
    t.push(5); t.push(3); t.push(7);
    EXPECT_EQ(t.pop(), 3);
    EXPECT_EQ(t.pop(), 5);
    EXPECT_EQ(t.pop(), 7);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}