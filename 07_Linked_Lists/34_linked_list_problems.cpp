/*
 * =============================================================================
 *              LINKED LIST PROBLEMS — DSA + CP
 * =============================================================================
 *
 * Classic interview and CP problems:
 * 1. Floyd's Cycle Detection + Find cycle start
 * 2. Flatten a multilevel linked list
 * 3. Clone linked list with random pointers
 * 4. LRU Cache (DLL + HashMap)
 * 5. Reverse in groups of K
 * 6. Check if palindrome
 * 7. Add two numbers as linked lists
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

ListNode* create(vector<int>& v) {
    ListNode d(0); ListNode* t = &d;
    for (int x : v) { t->next = new ListNode(x); t = t->next; }
    return d.next;
}
void pr(ListNode* h) { while (h) { cout << h->val; h = h->next; if (h) cout << "->"; } cout << "\n"; }

// ── 1. FLOYD'S CYCLE: Find start of cycle ──
ListNode* cycleStart(ListNode* head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next; fast = fast->next->next;
        if (slow == fast) {
            slow = head;
            while (slow != fast) { slow = slow->next; fast = fast->next; }
            return slow;
        }
    }
    return nullptr;
}

// ── 2. REVERSE IN GROUPS OF K ──
ListNode* reverseKGroup(ListNode* head, int k) {
    // Check if k nodes available
    ListNode* curr = head;
    for (int i = 0; i < k; i++) { if (!curr) return head; curr = curr->next; }
    // Reverse k nodes
    ListNode *prev = nullptr, *c = head, *nxt;
    for (int i = 0; i < k; i++) { nxt = c->next; c->next = prev; prev = c; c = nxt; }
    head->next = reverseKGroup(c, k);
    return prev;
}

// ── 3. CHECK PALINDROME ──
bool isPalindromeLL(ListNode* head) {
    // Find middle, reverse second half, compare
    ListNode *slow = head, *fast = head;
    while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }
    ListNode *secondHalf = slow->next;
    // Reverse second half
    ListNode *prev = nullptr, *curr = secondHalf;
    while (curr) { ListNode* n = curr->next; curr->next = prev; prev = curr; curr = n; }
    // Compare
    ListNode *p1 = head, *p2 = prev;
    while (p2) {
        if (p1->val != p2->val) return false;
        p1 = p1->next; p2 = p2->next;
    }
    return true;
}

// ── 4. ADD TWO NUMBERS ──
// Numbers stored in reverse (LeetCode 2).
ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
    ListNode dummy(0); ListNode* tail = &dummy;
    int carry = 0;
    while (l1 || l2 || carry) {
        int sum = carry;
        if (l1) { sum += l1->val; l1 = l1->next; }
        if (l2) { sum += l2->val; l2 = l2->next; }
        tail->next = new ListNode(sum % 10);
        tail = tail->next;
        carry = sum / 10;
    }
    return dummy.next;
}

// ── 5. LRU CACHE ──
class LRUCache {
    int cap;
    list<pair<int,int>> dll; // {key, value}, front = most recent
    unordered_map<int, list<pair<int,int>>::iterator> mp;
public:
    LRUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        if (mp.find(key) == mp.end()) return -1;
        dll.splice(dll.begin(), dll, mp[key]); // Move to front
        return mp[key]->second;
    }

    void put(int key, int value) {
        if (mp.find(key) != mp.end()) {
            mp[key]->second = value;
            dll.splice(dll.begin(), dll, mp[key]);
            return;
        }
        if ((int)dll.size() == cap) {
            mp.erase(dll.back().first);
            dll.pop_back();
        }
        dll.push_front({key, value});
        mp[key] = dll.begin();
    }
};

// ── 6. CLONE LIST WITH RANDOM POINTER ──
struct RandNode {
    int val;
    RandNode *next, *random;
    RandNode(int v) : val(v), next(nullptr), random(nullptr) {}
};

RandNode* cloneWithRandom(RandNode* head) {
    if (!head) return nullptr;
    // Step 1: Interleave cloned nodes
    RandNode* curr = head;
    while (curr) {
        RandNode* clone = new RandNode(curr->val);
        clone->next = curr->next;
        curr->next = clone;
        curr = clone->next;
    }
    // Step 2: Set random pointers
    curr = head;
    while (curr) {
        if (curr->random) curr->next->random = curr->random->next;
        curr = curr->next->next;
    }
    // Step 3: Separate lists
    RandNode* cloneHead = head->next;
    curr = head;
    while (curr) {
        RandNode* clone = curr->next;
        curr->next = clone->next;
        clone->next = clone->next ? clone->next->next : nullptr;
        curr = curr->next;
    }
    return cloneHead;
}

// ── 7. INTERSECTION OF TWO LISTS ──
ListNode* getIntersection(ListNode* a, ListNode* b) {
    ListNode *pa = a, *pb = b;
    while (pa != pb) {
        pa = pa ? pa->next : b;
        pb = pb ? pb->next : a;
    }
    return pa;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== LINKED LIST PROBLEMS DEMO ===\n\n";

    // Reverse K group
    vector<int> v1 = {1,2,3,4,5};
    ListNode* h1 = create(v1);
    cout << "1. Reverse K=2: "; pr(reverseKGroup(h1, 2));

    // Palindrome
    vector<int> v2 = {1,2,3,2,1};
    ListNode* h2 = create(v2);
    cout << "2. Palindrome {1,2,3,2,1}: " << (isPalindromeLL(h2)?"Yes":"No") << "\n";

    // Add two numbers
    vector<int> va = {2,4,3}, vb = {5,6,4}; // 342 + 465 = 807
    ListNode* la = create(va), *lb = create(vb);
    cout << "3. Add 342+465: "; pr(addTwoNumbers(la, lb));

    // LRU Cache
    cout << "4. LRU Cache:\n";
    LRUCache lru(2);
    lru.put(1, 1); lru.put(2, 2);
    cout << "   get(1) = " << lru.get(1) << "\n";
    lru.put(3, 3); // evicts key 2
    cout << "   get(2) = " << lru.get(2) << " (evicted)\n";

    return 0;
}
