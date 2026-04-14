/*
 * =============================================================================
 *           DOUBLY & CIRCULAR LINKED LISTS — DSA + CP
 * =============================================================================
 *
 * DOUBLY LINKED LIST: Each node has prev and next pointers.
 *   - Insert/delete at known node: O(1)
 *   - Traverse both directions
 *   - Extra space for prev pointer
 *
 * CIRCULAR LINKED LIST: Last node points back to head.
 *   - Useful for round-robin, Josephus, circular buffers
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── DOUBLY LINKED LIST ──
struct DLLNode {
    int val;
    DLLNode *prev, *next;
    DLLNode(int v) : val(v), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
public:
    DLLNode *head, *tail;
    int size;

    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    void pushFront(int val) {
        DLLNode* node = new DLLNode(val);
        node->next = head;
        if (head) head->prev = node;
        head = node;
        if (!tail) tail = node;
        size++;
    }

    void pushBack(int val) {
        DLLNode* node = new DLLNode(val);
        node->prev = tail;
        if (tail) tail->next = node;
        tail = node;
        if (!head) head = node;
        size++;
    }

    void popFront() {
        if (!head) return;
        DLLNode* t = head;
        head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
        delete t; size--;
    }

    void popBack() {
        if (!tail) return;
        DLLNode* t = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        delete t; size--;
    }

    void insertAfter(DLLNode* node, int val) {
        DLLNode* newNode = new DLLNode(val);
        newNode->prev = node;
        newNode->next = node->next;
        if (node->next) node->next->prev = newNode;
        else tail = newNode;
        node->next = newNode;
        size++;
    }

    void deleteNode(DLLNode* node) {
        if (node->prev) node->prev->next = node->next;
        else head = node->next;
        if (node->next) node->next->prev = node->prev;
        else tail = node->prev;
        delete node; size--;
    }

    void printForward() {
        DLLNode* curr = head;
        while (curr) { cout << curr->val; curr = curr->next; if (curr) cout << " <-> "; }
        cout << "\n";
    }

    void printBackward() {
        DLLNode* curr = tail;
        while (curr) { cout << curr->val; curr = curr->prev; if (curr) cout << " <-> "; }
        cout << "\n";
    }

    DLLNode* reverse() {
        DLLNode* curr = head;
        swap(head, tail);
        while (curr) { swap(curr->prev, curr->next); curr = curr->prev; }
        return head;
    }
};

// ── CIRCULAR LINKED LIST ──
struct CLLNode {
    int val;
    CLLNode* next;
    CLLNode(int v) : val(v), next(nullptr) {}
};

class CircularLinkedList {
public:
    CLLNode* tail; // Points to last node (whose next = head)
    int size;

    CircularLinkedList() : tail(nullptr), size(0) {}

    void insert(int val) {
        CLLNode* node = new CLLNode(val);
        if (!tail) { tail = node; node->next = node; }
        else { node->next = tail->next; tail->next = node; tail = node; }
        size++;
    }

    void insertFront(int val) {
        CLLNode* node = new CLLNode(val);
        if (!tail) { tail = node; node->next = node; }
        else { node->next = tail->next; tail->next = node; }
        size++;
    }

    void deleteVal(int val) {
        if (!tail) return;
        CLLNode* curr = tail;
        do {
            if (curr->next->val == val) {
                CLLNode* t = curr->next;
                if (t == tail) tail = (curr == tail) ? nullptr : curr;
                curr->next = t->next;
                delete t; size--;
                return;
            }
            curr = curr->next;
        } while (curr != tail);
    }

    void print() {
        if (!tail) { 
            cout << "(empty)\n"; 
            return; 
        }
        CLLNode* curr = tail->next;
        do { 
            cout << curr->val << " -> "; 
            curr = curr->next; 
        } while (curr != tail->next);
        cout << "(back to head)\n";
    }
};

// ── JOSEPHUS PROBLEM (Circular List) ──
// n people, eliminate every k-th. Return last standing (1-indexed).
int josephusCircularList(int n, int k) {
    CLLNode* head = new CLLNode(1);
    CLLNode* curr = head;
    for (int i = 2; i <= n; i++) {
        curr->next = new CLLNode(i);
        curr = curr->next;
    }
    curr->next = head; // Make circular

    CLLNode* prev = curr;
    curr = head;
    while (curr->next != curr) {
        for (int i = 1; i < k; i++) { prev = curr; curr = curr->next; }
        prev->next = curr->next;
        CLLNode* t = curr;
        curr = curr->next;
        delete t;
    }
    int survivor = curr->val;
    delete curr;
    return survivor;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== DOUBLY & CIRCULAR LINKED LIST DEMO ===\n\n";

    // Doubly Linked List
    DoublyLinkedList dll;
    dll.pushBack(1); dll.pushBack(2); dll.pushBack(3);
    dll.pushFront(0);
    cout << "DLL Forward:  "; dll.printForward();
    cout << "DLL Backward: "; dll.printBackward();
    dll.reverse();
    cout << "DLL Reversed: "; dll.printForward();
    cout << "\n";

    // Circular Linked List
    CircularLinkedList cll;
    cll.insert(1); cll.insert(2); cll.insert(3); cll.insert(4);
    cout << "CLL: "; cll.print();
    cll.deleteVal(3);
    cout << "After deleting 3: "; cll.print();
    cout << "\n";

    // Josephus
    cout << "Josephus (n=7, k=3): survivor is person " << josephusCircularList(7, 3) << "\n";

    return 0;
}
