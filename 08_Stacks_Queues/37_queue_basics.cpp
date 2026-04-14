/*
 * =============================================================================
 *                   QUEUE BASICS — DSA + CP
 * =============================================================================
 *
 * QUEUE: FIFO (First In First Out). enqueue, dequeue, front, back all O(1).
 * Types: Simple Queue, Circular Queue, Deque, Priority Queue.
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. QUEUE USING ARRAY (Circular) ──
class CircularQueue {
    int *arr, front_, rear_, cap, sz;
public:
    CircularQueue(int c) : cap(c), front_(0), rear_(-1), sz(0) { arr = new int[c]; }
    ~CircularQueue() { delete[] arr; }
    void enqueue(int x) { if (sz == cap) return; rear_ = (rear_+1)%cap; arr[rear_] = x; sz++; }
    int dequeue() { if (sz == 0) return -1; int v = arr[front_]; front_ = (front_+1)%cap; sz--; return v; }
    int front() { return sz ? arr[front_] : -1; }
    int back() { return sz ? arr[rear_] : -1; }
    int size() { return sz; }
    bool empty() { return sz == 0; }
};

// ── 2. QUEUE USING TWO STACKS ──
class QueueFromStacks {
    stack<int> in, out;
    void transfer() { while (!in.empty()) { out.push(in.top()); in.pop(); } }
public:
    void enqueue(int x) { in.push(x); }
    int dequeue() { if (out.empty()) transfer(); int v = out.top(); out.pop(); return v; }
    int front() { if (out.empty()) transfer(); return out.top(); }
    bool empty() { return in.empty() && out.empty(); }
};

// ── 3. STACK USING TWO QUEUES ──
class StackFromQueues {
    queue<int> q1, q2;
public:
    void push(int x) { q2.push(x); while (!q1.empty()) { q2.push(q1.front()); q1.pop(); } swap(q1, q2); }
    int pop() { int v = q1.front(); q1.pop(); return v; }
    int top() { return q1.front(); }
    bool empty() { return q1.empty(); }
};

// ── 4. FIRST NON-REPEATING IN STREAM ──
string firstNonRepeating(const string& stream) {
    queue<char> q;
    int freq[26] = {};
    string result;
    for (char c : stream) {
        freq[c-'a']++;
        q.push(c);
        while (!q.empty() && freq[q.front()-'a'] > 1) q.pop();
        result += q.empty() ? '#' : q.front();
    }
    return result;
}

// ── 5. GENERATE BINARY NUMBERS 1 TO N ──
void generateBinary(int n) {
    queue<string> q;
    q.push("1");
    for (int i = 0; i < n; i++) {
        string s = q.front(); q.pop();
        cout << s << " ";
        q.push(s + "0");
        q.push(s + "1");
    }
    cout << "\n";
}

// ── 6. PRIORITY QUEUE (Max Heap by default in C++) ──
void priorityQueueDemo() {
    // Max heap
    priority_queue<int> maxPQ;
    maxPQ.push(10); maxPQ.push(30); maxPQ.push(20);
    cout << "   Max PQ top: " << maxPQ.top() << "\n"; // 30
    maxPQ.pop();
    cout << "   After pop: " << maxPQ.top() << "\n"; // 20

    // Min heap
    priority_queue<int, vector<int>, greater<int>> minPQ;
    minPQ.push(10); minPQ.push(30); minPQ.push(20);
    cout << "   Min PQ top: " << minPQ.top() << "\n"; // 10

    // Custom comparator (sort by second element of pair)
    auto cmp = [](pair<int,int>& a, pair<int,int>& b) { return a.second > b.second; };
    priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq(cmp);
    pq.push({1, 5}); pq.push({2, 3}); pq.push({3, 7});
    cout << "   Custom PQ: (" << pq.top().first << "," << pq.top().second << ")\n";
}

// ── 7. DEQUE OPERATIONS ──
void dequeDemo() {
    deque<int> dq;
    dq.push_back(1); dq.push_back(2);
    dq.push_front(0);
    cout << "   Deque: ";
    for (int x : dq) cout << x << " ";
    cout << "\n   Front: " << dq.front() << " Back: " << dq.back() << "\n";
    dq.pop_front(); dq.pop_back();
    cout << "   After pops: " << dq.front() << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== QUEUE BASICS DEMO ===\n\n";

    CircularQueue cq(5);
    cq.enqueue(10); cq.enqueue(20); cq.enqueue(30);
    cout << "1. Circular Queue: front=" << cq.front() << " back=" << cq.back() << "\n";
    cq.dequeue();
    cout << "   After dequeue: front=" << cq.front() << "\n\n";

    QueueFromStacks qfs;
    qfs.enqueue(1); qfs.enqueue(2); qfs.enqueue(3);
    cout << "2. Queue from stacks: " << qfs.dequeue() << " " << qfs.dequeue() << "\n\n";

    cout << "4. Non-repeating stream 'aabcbc': " << firstNonRepeating("aabcbc") << "\n\n";

    cout << "5. Binary 1 to 10: "; generateBinary(10); cout << "\n";

    cout << "6. Priority Queue:\n"; priorityQueueDemo(); cout << "\n";

    cout << "7. Deque:\n"; dequeDemo();

    return 0;
}
