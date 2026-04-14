/*
 * =============================================================================
 *                    STACK BASICS — DSA + CP
 * =============================================================================
 *
 * STACK: LIFO (Last In First Out). push, pop, top, empty all O(1).
 * Uses: Function call stack, undo/redo, expression evaluation, DFS.
 *
 * =============================================================================
 */

#include <bits/stdc++.h>
using namespace std;

// ── 1. STACK IMPLEMENTATION (Array-based) ──
class ArrayStack {
    int* arr; int tp, cap;
public:
    ArrayStack(int c=1000) : cap(c), tp(-1) { arr = new int[c]; }
    ~ArrayStack() { delete[] arr; }
    void push(int x) { if (tp < cap-1) arr[++tp] = x; }
    int pop() { return tp >= 0 ? arr[tp--] : -1; }
    int top() { return tp >= 0 ? arr[tp] : -1; }
    bool empty() { return tp == -1; }
    int size() { return tp+1; }
};

// ── 2. VALID PARENTHESES ──
bool isValid(const string& s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') st.push(c);
        else {
            if (st.empty()) return false;
            char t = st.top(); st.pop();
            if ((c == ')' && t != '(') || (c == '}' && t != '{') || (c == ']' && t != '[')) return false;
        }
    }
    return st.empty();
}

// ── 3. MIN STACK ── push, pop, top, getMin all O(1)
class MinStack {
    stack<long long> st;
    long long mn;
public:
    void push(int x) {
        if (st.empty()) { st.push(x); mn = x; }
        else if (x >= mn) { st.push(x); }
        else { st.push(2LL*x - mn); mn = x; } // Encode
    }
    void pop() {
        if (st.top() < mn) mn = 2*mn - st.top(); // Decode
        st.pop();
    }
    int top() { return st.top() < mn ? mn : st.top(); }
    int getMin() { return mn; }
};

// ── 4. INFIX TO POSTFIX ──
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}
string infixToPostfix(const string& expr) {
    string result; stack<char> st;
    for (char c : expr) {
        if (isalnum(c)) result += c;
        else if (c == '(') st.push(c);
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') { result += st.top(); st.pop(); }
            st.pop();
        } else {
            while (!st.empty() && precedence(st.top()) >= precedence(c))
                { result += st.top(); st.pop(); }
            st.push(c);
        }
    }
    while (!st.empty()) { result += st.top(); st.pop(); }
    return result;
}

// ── 5. EVALUATE POSTFIX ──
int evalPostfix(const string& expr) {
    stack<int> st;
    for (char c : expr) {
        if (isdigit(c)) st.push(c - '0');
        else {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            if (c == '+') st.push(a+b);
            else if (c == '-') st.push(a-b);
            else if (c == '*') st.push(a*b);
            else if (c == '/') st.push(a/b);
        }
    }
    return st.top();
}

// ── 6. SORT STACK USING RECURSION ──
void sortedInsert(stack<int>& st, int x) {
    if (st.empty() || x > st.top()) { st.push(x); return; }
    int t = st.top(); st.pop();
    sortedInsert(st, x);
    st.push(t);
}
void sortStack(stack<int>& st) {
    if (st.empty()) return;
    int x = st.top(); st.pop();
    sortStack(st);
    sortedInsert(st, x);
}

// ── 7. TWO STACKS IN ONE ARRAY ──
class TwoStacks {
    int* arr; int size, top1, top2;
public:
    TwoStacks(int n) : size(n), top1(-1), top2(n) { arr = new int[n]; }
    void push1(int x) { if (top1 < top2-1) arr[++top1] = x; }
    void push2(int x) { if (top1 < top2-1) arr[--top2] = x; }
    int pop1() { return top1 >= 0 ? arr[top1--] : -1; }
    int pop2() { return top2 < size ? arr[top2++] : -1; }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "=== STACK BASICS DEMO ===\n\n";

    cout << "1. Valid parentheses '()[]{}': " << (isValid("()[]{}")?"Yes":"No") << "\n";
    cout << "   Valid '(]': " << (isValid("(]")?"Yes":"No") << "\n";

    MinStack ms;
    ms.push(5); ms.push(3); ms.push(7);
    cout << "2. MinStack: min=" << ms.getMin() << " top=" << ms.top() << "\n";
    ms.pop();
    cout << "   After pop: min=" << ms.getMin() << "\n";

    cout << "3. Infix 'a+b*c': " << infixToPostfix("a+b*c") << "\n";
    cout << "   Infix '(a+b)*c': " << infixToPostfix("(a+b)*c") << "\n";

    cout << "4. Eval postfix '23*5+': " << evalPostfix("23*5+") << "\n";

    stack<int> sortSt;
    sortSt.push(3); sortSt.push(1); sortSt.push(4); sortSt.push(2);
    sortStack(sortSt);
    cout << "5. Sorted stack: ";
    while (!sortSt.empty()) { cout << sortSt.top() << " "; sortSt.pop(); }
    cout << "\n";

    return 0;
}
