// Core data structures built from scratch: Linked List, Stack, Queue, BST
#include <iostream>
#include <stdexcept>
using namespace std;

// ---------- Singly Linked List ----------
class LinkedList {
    struct Node { int data; Node* next; };
    Node* head = nullptr;

public:
    ~LinkedList() {
        while (head) { Node* t = head; head = head->next; delete t; }
    }
    void pushFront(int v) { head = new Node{v, head}; }
    void pushBack(int v) {
        Node* n = new Node{v, nullptr};
        if (!head) { head = n; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = n;
    }
    bool remove(int v) {
        Node **pp = &head;
        while (*pp && (*pp)->data != v) pp = &(*pp)->next;
        if (!*pp) return false;
        Node* t = *pp; *pp = t->next; delete t;
        return true;
    }
    void reverse() {
        Node *prev = nullptr, *cur = head;
        while (cur) { Node* nx = cur->next; cur->next = prev; prev = cur; cur = nx; }
        head = prev;
    }
    void print() const {
        for (Node* c = head; c; c = c->next) cout << c->data << " -> ";
        cout << "NULL\n";
    }
};

// ---------- Stack (array based) ----------
class Stack {
    int arr[100]; int top = -1;
public:
    void push(int v) { if (top == 99) throw overflow_error("Stack overflow"); arr[++top] = v; }
    int pop() { if (top < 0) throw underflow_error("Stack underflow"); return arr[top--]; }
    int peek() const { if (top < 0) throw underflow_error("Stack empty"); return arr[top]; }
    bool empty() const { return top < 0; }
};

// ---------- Circular Queue ----------
class Queue {
    int arr[5]; int front = 0, count = 0;
    static const int CAP = 5;
public:
    void enqueue(int v) { if (count == CAP) throw overflow_error("Queue full"); arr[(front + count++) % CAP] = v; }
    int dequeue() { if (!count) throw underflow_error("Queue empty"); int v = arr[front]; front = (front + 1) % CAP; count--; return v; }
    bool empty() const { return count == 0; }
};

// ---------- Binary Search Tree ----------
class BST {
    struct Node { int key; Node *l, *r; };
    Node* root = nullptr;

    Node* insert(Node* n, int k) {
        if (!n) return new Node{k, nullptr, nullptr};
        if (k < n->key) n->l = insert(n->l, k);
        else if (k > n->key) n->r = insert(n->r, k);
        return n;
    }
    bool search(Node* n, int k) const {
        if (!n) return false;
        return k == n->key || (k < n->key ? search(n->l, k) : search(n->r, k));
    }
    void inorder(Node* n) const { if (n) { inorder(n->l); cout << n->key << " "; inorder(n->r); } }
    int height(Node* n) const { return n ? 1 + max(height(n->l), height(n->r)) : 0; }
    void destroy(Node* n) { if (n) { destroy(n->l); destroy(n->r); delete n; } }

public:
    ~BST() { destroy(root); }
    void insert(int k) { root = insert(root, k); }
    bool search(int k) const { return search(root, k); }
    void inorder() const { inorder(root); cout << "\n"; }
    int height() const { return height(root); }
};

int main() {
    cout << "== Linked List ==\n";
    LinkedList ll;
    ll.pushBack(2); ll.pushBack(3); ll.pushFront(1);
    ll.print();
    ll.reverse(); ll.print();
    ll.remove(2); ll.print();

    cout << "\n== Stack (LIFO) ==\n";
    Stack s;
    for (int i = 1; i <= 3; i++) s.push(i * 10);
    while (!s.empty()) cout << s.pop() << " ";
    cout << "\n";

    cout << "\n== Circular Queue ==\n";
    Queue q;
    for (int i = 1; i <= 5; i++) q.enqueue(i);
    try { q.enqueue(6); } catch (const exception& e) { cout << "Caught: " << e.what() << "\n"; }
    cout << q.dequeue() << " " << q.dequeue() << "\n";
    q.enqueue(7);

    cout << "\n== BST ==\n";
    BST t;
    for (int k : {50, 30, 70, 20, 40, 60, 80}) t.insert(k);
    t.inorder();
    cout << "Search 60: " << (t.search(60) ? "found" : "not found") << "\n";
    cout << "Height: " << t.height() << "\n";
    return 0;
}
