#include <cstdio>
#include <iostream>

using namespace std;

template<typename T>
class LinkedList {
protected:
    struct Node {
        T data;
        Node *prev, *next;
        Node(const T& val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node *head, *tail;
    int count;

    void clear() {
        Node *curr = head;
        while (curr) {
            Node *next = curr->next;
            delete curr;
            curr = next;
        }
        head = tail = nullptr;
        count = 0;
    }

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), count(0) {
        Node *curr = other.head;
        while (curr) {
            pushBack(curr->data);
            curr = curr->next;
        }
    }

    ~LinkedList() {
        clear();
    }

    void pushFront(T val) {
        Node *node = new Node(val);
        if (!head) {
            head = tail = node;
        } else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        count++;
    }

    void pushBack(T val) {
        Node *node = new Node(val);
        if (!tail) {
            head = tail = node;
        } else {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
        count++;
    }

    T popFront() {
        if (!head) return T();
        Node *old = head;
        T val = old->data;
        head = head->next;
        if (head) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        delete old;
        count--;
        return val;
    }

    T popBack() {
        if (!tail) return T();
        Node *old = tail;
        T val = old->data;
        tail = tail->prev;
        if (tail) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
        delete old;
        count--;
        return val;
    }

    int size() { return count; }

    void print() {
        Node *curr = head;
        while (curr) {
            cout << curr->data;
            if (curr->next) cout << " ";
            curr = curr->next;
        }
        cout << endl;
    }

    virtual const char* name() { return "LinkedList"; }
    virtual T peak() {
        if (head) return head->data;
        return T();
    }
    virtual T pop() { return popFront(); }
    virtual void push(T val) { pushFront(val); }
};

template<typename T>
class Stack : public LinkedList<T> {
public:
    virtual const char* name() { return "Stack"; }
    virtual T peak() { return this->head->data; }
    virtual T pop() { return this->popFront(); }
    virtual void push(T val) { this->pushFront(val); }
};

template<typename T>
class Queue : public LinkedList<T> {
public:
    virtual const char* name() { return "Queue"; }
    virtual T peak() { return this->head->data; }
    virtual T pop() { return this->popFront(); }
    virtual void push(T val) { this->pushBack(val); }
};
