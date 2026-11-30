
#include <iostream>
#include <string>
#include <cassert>
#include <stdexcept>
using namespace std;

// PART A - ARRAY STACK

template <class Type>
class stackType {
public:
    stackType(int stackSize = 100);
    ~stackType();
    stackType(const stackType&) = delete;
    stackType& operator=(const stackType&) = delete;

    void initializeStack();
    bool isEmptyStack() const;
    bool isFullStack() const;
    int size() const;

    void push(const Type& newItem);
    Type top() const;
    void pop();

protected:
    int maxStackSize;
    int stackTop;
    Type* list;
};

template <class Type>
stackType<Type>::stackType(int stackSize) {
    maxStackSize = (stackSize > 0) ? stackSize : 100;
    stackTop = 0;
    list = new Type[maxStackSize];
}

template <class Type>
stackType<Type>::~stackType() {
    delete[] list;
}

template <class Type>
void stackType<Type>::initializeStack() {
    stackTop = 0;
}

template <class Type>
bool stackType<Type>::isEmptyStack() const {
    return stackTop == 0;
}

template <class Type>
bool stackType<Type>::isFullStack() const {
    return stackTop == maxStackSize;
}

template <class Type>
int stackType<Type>::size() const {
    return stackTop;
}

// Q1
template <class Type>
void stackType<Type>::push(const Type& newItem) {
    if (isFullStack()) {
        cerr << "Stack is full" << endl;
        return;
    }
    list[stackTop] = newItem;
    stackTop++;
}

// Q2
template <class Type>
Type stackType<Type>::top() const {
    assert(!isEmptyStack());
    return list[stackTop - 1];
}

template <class Type>
void stackType<Type>::pop() {
    if (isEmptyStack()) {
        cerr << "Stack is empty" << endl;
        return;
    }
    stackTop--;
}

// PART B - LINKED STACK

template <class Type>
struct nodeType {
    Type info;
    nodeType<Type>* link;
};

template <class Type>
class linkedStackType {
public:
    linkedStackType();
    ~linkedStackType();
    linkedStackType(const linkedStackType&) = delete;
    linkedStackType& operator=(const linkedStackType&) = delete;

    void initializeStack();
    bool isEmptyStack() const;

    void push(const Type& newItem);
    Type top() const;
    void pop();

protected:
    nodeType<Type>* stackTop;
};

template <class Type>
linkedStackType<Type>::linkedStackType() {
    stackTop = nullptr;
}

template <class Type>
linkedStackType<Type>::~linkedStackType() {
    initializeStack();
}

template <class Type>
void linkedStackType<Type>::initializeStack() {
    while (stackTop != nullptr) {
        nodeType<Type>* temp = stackTop;
        stackTop = stackTop->link;
        delete temp;
    }
}

template <class Type>
bool linkedStackType<Type>::isEmptyStack() const {
    return stackTop == nullptr;
}

// Q3
template <class Type>
void linkedStackType<Type>::push(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = stackTop;
    stackTop = newNode;
}

template <class Type>
Type linkedStackType<Type>::top() const {
    assert(!isEmptyStack());
    return stackTop->info;
}

template <class Type>
void linkedStackType<Type>::pop() {
    if (isEmptyStack()) {
        cerr << "Stack is empty" << endl;
        return;
    }

    nodeType<Type>* temp = stackTop;
    stackTop = stackTop->link;
    delete temp;
}

// PART C - CIRCULAR ARRAY QUEUE

template <class Type>
class queueType {
public:
    queueType(int queueSize = 100);
    ~queueType();
    queueType(const queueType&) = delete;
    queueType& operator=(const queueType&) = delete;

    void initializeQueue();
    bool isEmptyQueue() const;
    bool isFullQueue() const;
    int size() const;

    void addQueue(const Type& newItem);
    Type front() const;
    Type back() const;
    void deleteQueue();

protected:
    int maxQueueSize;
    int count;
    int queueFront;
    int queueRear;
    Type* list;
};

template <class Type>
queueType<Type>::queueType(int queueSize) {
    maxQueueSize = (queueSize > 0) ? queueSize : 100;
    list = new Type[maxQueueSize];
    initializeQueue();
}

template <class Type>
queueType<Type>::~queueType() {
    delete[] list;
}

template <class Type>
void queueType<Type>::initializeQueue() {
    queueFront = 0;
    queueRear = maxQueueSize - 1;
    count = 0;
}

template <class Type>
bool queueType<Type>::isEmptyQueue() const {
    return count == 0;
}

template <class Type>
bool queueType<Type>::isFullQueue() const {
    return count == maxQueueSize;
}

template <class Type>
int queueType<Type>::size() const {
    return count;
}

// Q4
template <class Type>
void queueType<Type>::addQueue(const Type& newItem) {
    if (isFullQueue()) {
        cerr << "Queue is full" << endl;
        return;
    }

    queueRear = (queueRear + 1) % maxQueueSize;
    list[queueRear] = newItem;
    count++;
}

// Q5
template <class Type>
Type queueType<Type>::front() const {
    assert(!isEmptyQueue());
    return list[queueFront];
}

template <class Type>
Type queueType<Type>::back() const {
    assert(!isEmptyQueue());
    return list[queueRear];
}

template <class Type>
void queueType<Type>::deleteQueue() {
    if (isEmptyQueue()) {
        cerr << "Queue is empty" << endl;
        return;
    }

    queueFront = (queueFront + 1) % maxQueueSize;
    count--;
}

// PART D - LINKED QUEUE

template <class Type>
class linkedQueueType {
public:
    linkedQueueType();
    ~linkedQueueType();
    linkedQueueType(const linkedQueueType&) = delete;
    linkedQueueType& operator=(const linkedQueueType&) = delete;

    void initializeQueue();
    bool isEmptyQueue() const;

    void addQueue(const Type& newItem);
    void deleteQueue();
    Type front() const;
    Type back() const;

protected:
    nodeType<Type>* queueFront;
    nodeType<Type>* queueRear;
};

template <class Type>
linkedQueueType<Type>::linkedQueueType() {
    queueFront = nullptr;
    queueRear = nullptr;
}

template <class Type>
linkedQueueType<Type>::~linkedQueueType() {
    initializeQueue();
}

template <class Type>
void linkedQueueType<Type>::initializeQueue() {
    while (queueFront != nullptr) {
        nodeType<Type>* temp = queueFront;
        queueFront = queueFront->link;
        delete temp;
    }
    queueRear = nullptr;
}

template <class Type>
bool linkedQueueType<Type>::isEmptyQueue() const {
    return queueFront == nullptr;
}

template <class Type>
Type linkedQueueType<Type>::front() const {
    assert(queueFront != nullptr);
    return queueFront->info;
}

template <class Type>
Type linkedQueueType<Type>::back() const {
    assert(queueRear != nullptr);
    return queueRear->info;
}

// Q6
template <class Type>
void linkedQueueType<Type>::addQueue(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = nullptr;

    if (isEmptyQueue()) {
        queueFront = newNode;
    } else {
        queueRear->link = newNode;
    }

    queueRear = newNode;
}

template <class Type>
void linkedQueueType<Type>::deleteQueue() {
    if (isEmptyQueue()) {
        cerr << "Queue is empty" << endl;
        return;
    }

    nodeType<Type>* temp = queueFront;
    queueFront = queueFront->link;
    delete temp;

    if (queueFront == nullptr) {
        queueRear = nullptr;
    }
}

// PART E - APPLICATION

// Q7
bool isBalanced(const string& text) {
    linkedStackType<char> brackets;

    for (char ch : text) {
        if (ch == '(' || ch == '[' || ch == '{') {
            brackets.push(ch);
        }
        else if (ch == ')' || ch == ']' || ch == '}') {
            if (brackets.isEmptyStack()) {
                return false;
            }

            char opening = brackets.top();

            if ((ch == ')' && opening != '(') ||
                (ch == ']' && opening != '[') ||
                (ch == '}' && opening != '{')) {
                return false;
            }

            brackets.pop();
        }
    }

    return brackets.isEmptyStack();
}

// EXAMPLE MAIN

#ifndef AUTOGRADING
int main() {
    cout << "=== Q1-Q2: array stack ===" << endl;
    try {
        stackType<int> s(5);
        s.push(10);
        s.push(20);
        s.push(30);
        cout << "pushed 10 20 30, size = " << s.size() << endl;
        cout << "top = " << s.top() << endl;
        s.pop();
        cout << "after pop, top = " << s.top() << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== Q3: linked stack ===" << endl;
    try {
        linkedStackType<string> ls;
        ls.push("a");
        ls.push("b");
        ls.push("c");
        cout << "pop order (LIFO): ";
        while (!ls.isEmptyStack()) {
            cout << ls.top() << " ";
            ls.pop();
        }
        cout << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== Q4-Q5: circular queue ===" << endl;
    try {
        queueType<int> q(3);
        q.addQueue(1);
        q.addQueue(2);
        q.addQueue(3);
        cout << "front / back = "
             << q.front() << " / " << q.back() << endl;
        q.deleteQueue();
        q.addQueue(4);
        cout << "after delete + add 4: front / back = "
             << q.front() << " / " << q.back() << endl;
        cout << "dequeue order (FIFO): ";
        while (!q.isEmptyQueue()) {
            cout << q.front() << " ";
            q.deleteQueue();
        }
        cout << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== Q6: linked queue ===" << endl;
    try {
        linkedQueueType<int> lq;
        for (int x : {5, 6, 7}) {
            lq.addQueue(x);
        }

        cout << "dequeue order (FIFO): ";
        while (!lq.isEmptyQueue()) {
            cout << lq.front() << " ";
            lq.deleteQueue();
        }
        cout << endl;

        lq.addQueue(8);
        cout << "after emptying + add 8: front / back = "
             << lq.front() << " / " << lq.back() << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== Q7: isBalanced ===" << endl;
    try {
        for (string t : {
            "{[()()]}",
            "if (a[i]) { x(); }",
            "([)]",
            "(()",
            "())"
        }) {
            cout << (isBalanced(t) ? "true " : "false")
                 << "  " << t << endl;
        }
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== DONE ===  (push to GitHub to see your score)" << endl;
    return 0;
}
#endif
