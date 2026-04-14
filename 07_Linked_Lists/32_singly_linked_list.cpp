/*
 * =============================================================================
 *                SINGLY LINKED LIST — DSA + CP
 * =============================================================================
 *
 * LINKED LIST: Elements stored in nodes, each pointing to the next.
 * - Dynamic size, no contiguous memory needed
 * - Insertion/deletion at head: O(1)
 * - Access by index: O(n) (no random access)
 * - Search: O(n)
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

// ── UTILITY: Create list from vector ──
ListNode* createList(vector<int>& v) {
    ListNode dummy(0); ListNode* tail = &dummy;
    for (int x : v) { tail->next = new ListNode(x); tail = tail->next; }
    return dummy.next;
}
void printList(ListNode* head) {
    while (head) { cout << head->val; head = head->next; if (head) cout << " -> "; }
    cout << "\n";
}

// ── 1. INSERT AT HEAD / TAIL / POSITION ──
ListNode* insertHead(ListNode* head, int val) {
    ListNode* node = new ListNode(val);
    node->next = head;
    return node;
}
ListNode* insertTail(ListNode* head, int val) {
    ListNode* node = new ListNode(val);
    if (!head) return node;
    ListNode* curr = head;
    while (curr->next) curr = curr->next;
    curr->next = node;
    return head;
}
ListNode* insertAt(ListNode* head, int pos, int val) {
    if (pos == 0) return insertHead(head, val);
    ListNode* curr = head;
    for (int i = 0; i < pos-1 && curr; i++) curr = curr->next;
    if (!curr) return head;
    ListNode* node = new ListNode(val);
    node->next = curr->next;
    curr->next = node;
    return head;
}

// ── 2. DELETE NODE ──
ListNode* deleteVal(ListNode* head, int val) {
    if (!head) return nullptr;
    if (head->val == val) { 
        ListNode* t = head->next; 
        delete head; 
        return t; 
    }
    ListNode* curr = head;
    while (curr->next && curr->next->val != val) curr = curr->next;
    if (curr->next) { 
        ListNode* t = curr->next; 
        curr->next = t->next; 
        delete t; }
    return head;
}

// ── 3. REVERSE LINKED LIST ──
// Iterative: O(n) time, O(1) space
ListNode* reverseIterative(ListNode* head) {
    ListNode *prev = nullptr, *curr = head;
    while (curr) { ListNode* nxt = curr->next; curr->next = prev; prev = curr; curr = nxt; }
    return prev;
}
// Recursive: O(n) time, O(n) stack
ListNode* reverseRecursive(ListNode* head) {
    if (!head || !head->next) return head;
    ListNode* newHead = reverseRecursive(head->next);
    head->next->next = head;
    head->next = nullptr;
    return newHead;
}

// ── 4. FIND MIDDLE (Slow-Fast Pointer) ──
ListNode* findMiddle(ListNode* head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}

// ── 5. DETECT CYCLE (Floyd's) ──
bool hasCycle(ListNode* head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next; fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

// ── 6. NTH NODE FROM END ──
ListNode* nthFromEnd(ListNode* head, int n) {
    ListNode *fast = head, *slow = head;
    for (int i = 0; i < n; i++) fast = fast->next;
    while (fast) { slow = slow->next; fast = fast->next; }
    return slow;
}

// ── 7. MERGE TWO SORTED LISTS ──
ListNode* mergeSorted(ListNode* a, ListNode* b) {
    ListNode dummy(0); ListNode* tail = &dummy;
    while (a && b) {
        if (a->val <= b->val) { tail->next = a; a = a->next; }
        else { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

// ── 8. REMOVE DUPLICATES FROM SORTED LIST ──
ListNode* removeDuplicates(ListNode* head) {
    ListNode* curr = head;
    while (curr && curr->next) {
        if (curr->val == curr->next->val) {
            ListNode* t = curr->next; curr->next = t->next; delete t;
        } else curr = curr->next;
    }
    return head;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== SINGLY LINKED LIST DEMO ===\n\n";

    vector<int> v = {1,2,3,4,5};
    ListNode* head = createList(v);
    cout << "List: "; printList(head);

    head = insertHead(head, 0);
    cout << "Insert 0 at head: "; printList(head);

    head = insertTail(head, 6);
    cout << "Insert 6 at tail: "; printList(head);

    head = insertAt(head, 3, 99);
    cout << "Insert 99 at pos 3: "; printList(head);

    head = deleteVal(head, 99);
    cout << "Delete 99: "; printList(head);

    head = reverseIterative(head);
    cout << "Reversed: "; printList(head);

    cout << "Middle: " << findMiddle(head)->val << "\n";
    cout << "Has cycle: " << (hasCycle(head)?"Yes":"No") << "\n";
    cout << "2nd from end: " << nthFromEnd(head, 2)->val << "\n";

    vector<int> v1 = {1,3,5}, v2 = {2,4,6};
    ListNode* a = createList(v1), *b = createList(v2);
    ListNode* merged = mergeSorted(a, b);
    cout << "Merged sorted: "; printList(merged);

    return 0;
}
