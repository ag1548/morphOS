#pragma once

#include <common.h>

namespace AG {

template<typename T>
class Node {
public:
    Node();
    ~Node();

private:
    Node *next;
    T     value;
};

template<typename T>
class LinkedList {

public:
    LinkedList() {}
    ~LinkedList() {}

    void clear();
    void push_back(T);

private:
    Node<T>     *m_head = {nullptr};
    unsigned int m_size = {0};
};

template<typename T>
void LinkedList<T>::clear() {
    Node<T> *current = m_head;
    while (current) {
        Node<T> *next = current->next;
        delete current;
        current = next;
    }
    m_head = nullptr;
    m_size = 0;
}

template<typename T>
void LinkedList<T>::push_back(T) {
    CRASH("NotImplemented");
}

} // namespace AG

using AG::LinkedList;
