//
// File: stack.hpp
//
// Programmer:
// Date:        Spring 2025
//
//
// Do not change the names of the classes or methods.  Otherwise, instructor
//  tests will not work.
//
#ifndef CS2_STACK_HPP_
#define CS2_STACK_HPP_

#include <new>
#include <cassert>

template<typename T> 
class Node {
    public:
    T data;
    Node* next;

    Node(const T& d, Node* n = nullptr)
        : data(d), next(n) {}

};

// CLASS INV:
//
template <typename T>
class Stack {
public:
    Stack();
    Stack(const Stack<T>&);
    ~Stack();
    void swap(Stack<T>&);
    Stack<T>& operator=(const Stack<T>&);
    bool operator==(const Stack<T>&) const;

    bool empty() const;
    bool full() const;
    T top() const;
    T pop();
    void push(const T&);

private:
	Node<T> *tos;
};
template <typename T>
Stack<T>::Stack() : tos(nullptr) {}

template <typename T>
Stack<T>::Stack(const Stack<T>& other) : tos(nullptr) {
    if (other.tos == nullptr) return;

    // Copy into reversed chain
    Node<T>* rev = nullptr;
    for (Node<T>* cur = other.tos; cur != nullptr; cur = cur->next) {
        rev = new Node<T>(cur->data, rev);
    }
    // Reverse back into this stack
    while (rev != nullptr) {
        push(rev->data);
        Node<T>* tmp = rev;
        rev = rev->next;
        delete tmp;
    }
}
template <typename T>
Stack<T>::~Stack() {
    while (tos != nullptr) {
        Node<T>* tmp = tos;
        tos = tos->next;
        delete tmp;
    }
}

template <typename T>
void Stack<T>::swap(Stack<T>& other) {
    Node<T>* tmp = tos;
    tos = other.tos;
    other.tos = tmp;
}

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack<T>& rhs) {
    if (this != &rhs) {
        Stack<T> temp(rhs); // copy
        swap(temp);         // constant-time swap
    }
    return *this;
}
template <typename T>
bool Stack<T>::operator==(const Stack<T>& rhs) const {
    Node<T>* a = tos;
    Node<T>* b = rhs.tos;
    while (a != nullptr && b != nullptr) {
        if (!(a->data == b->data)) return false;
        a = a->next;
        b = b->next;
    }
    return a == nullptr && b == nullptr;
}

template <typename T>
bool Stack<T>::empty() const {
    return tos == nullptr;
}

template <typename T>
bool Stack<T>::full() const {
    return false; // dynamic stack never full
}

template <typename T>
T Stack<T>::top() const {
    assert(tos != nullptr);
    return tos->data;
}
template <typename T>
T Stack<T>::pop() {
    assert(tos != nullptr);
    Node<T>* tmp = tos;
    T val = tmp->data;
    tos = tos->next;
    delete tmp;
    return val;
}

template <typename T>
void Stack<T>::push(const T& value) {
    tos = new Node<T>(value, tos);
}

#endif