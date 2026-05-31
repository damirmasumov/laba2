#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <cstddef>
#include <utility>
#include "SequenceException.h"

template <class T>
class LinkedList {
private:
    struct Node {
        T item;
        Node* next;

        Node(T item) : item(item), next(nullptr) {}
    };

    Node* head;
    Node* tail;

public:
    class Iterator {
    private:
        Node* current;
    public:
        Iterator(Node* node) : current(node) {}

        T operator*() const {
            return current->item;
        }

        Iterator& operator++() {
            if (current != nullptr) {
                current = current->next;
            }
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return this->current != other.current;
        }
    };

    LinkedList() : head(nullptr), tail(nullptr) {}

    LinkedList(T* items, size_t count) : head(nullptr), tail(nullptr) {
        for (size_t i = 0; i < count; ++i) {
            Append(items[i]);
        }
    }

    LinkedList(const LinkedList<T>& list) : head(nullptr), tail(nullptr) {
        Node* current = list.head;
        while (current != nullptr) {
            Append(current->item);
            current = current->next;
        }
    }

    LinkedList(LinkedList<T>&& other) : head(other.head), tail(other.tail) {
        other.head = nullptr;
        other.tail = nullptr;
    }

    ~LinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    Iterator begin() const {
        return Iterator(head);
    }

    Iterator end() const {
        return Iterator(nullptr);
    }

    T GetFirst() const {
        if (head == nullptr) {
            throw EmptyCollectionException("LinkedList");
        }
        return head->item;
    }

    T GetLast() const {
        if (tail == nullptr) {
            throw EmptyCollectionException("LinkedList");
        }
        return tail->item;
    }

    T Get(size_t index) const {
        Node* current = head;
        for (size_t i = 0; i < index; ++i) {
            if (current == nullptr) {
                throw IndexOutOfRangeException(index, GetLength());
            }
            current = current->next;
        }
        if (current == nullptr) {
            throw IndexOutOfRangeException(index, GetLength());
        }
        return current->item;
    }

    size_t GetLength() const {
        size_t count = 0;
        Node* current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }

    LinkedList<T>* GetSubList(size_t startIndex, size_t endIndex) const {
        if (startIndex > endIndex) {
            throw IndexOutOfRangeException(startIndex, GetLength());
        }

        LinkedList<T>* subList = new LinkedList<T>();
        Node* current = head;
        size_t currentIndex = 0;

        while (current != nullptr && currentIndex <= endIndex) {
            if (currentIndex >= startIndex) {
                subList->Append(current->item);
            }
            current = current->next;
            currentIndex++;
        }

        if (currentIndex <= endIndex) {
            delete subList;
            throw IndexOutOfRangeException(endIndex, GetLength());
        }

        return subList;
    }

    void Append(T item) {
        Node* newNode = new Node(item);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void Prepend(T item) {
        Node* newNode = new Node(item);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            newNode->next = head;
            head = newNode;
        }
    }

    void InsertAt(T item, size_t index) {
        if (index == 0) {
            Prepend(item);
            return;
        }

        Node* current = head;
        for (size_t i = 0; i < index - 1; ++i) {
            if (current == nullptr) {
                throw IndexOutOfRangeException(index, GetLength() + 1);
            }
            current = current->next;
        }

        if (current == nullptr) {
            throw IndexOutOfRangeException(index, GetLength() + 1);
        }

        if (current == tail) {
            Append(item);
            return;
        }

        Node* newNode = new Node(item);
        newNode->next = current->next;
        current->next = newNode;
    }

    LinkedList<T>* Concat(LinkedList<T>* list) const {
        LinkedList<T>* newList = new LinkedList<T>(*this);
        Node* current = list->head;
        while (current != nullptr) {
            newList->Append(current->item);
            current = current->next;
        }
        return newList;
    }
};

#endif