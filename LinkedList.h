#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdexcept>
#include <cstddef>

template <class T>
class LinkedList {
private:
    struct Node {
        T item;
        Node* next;

        Node(T item) {
            this->item = item;
            this->next = nullptr;
        }
    };

    Node* head;
    Node* tail;
    size_t size;

public:
    LinkedList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    LinkedList(T* items, size_t count) {
        head = nullptr;
        tail = nullptr;
        size = 0;
        for (size_t i = 0; i < count; ++i) {
            Append(items[i]);
        }
    }

    LinkedList(const LinkedList<T>& list) {
        head = nullptr;
        tail = nullptr;
        size = 0;
        Node* current = list.head;
        while (current != nullptr) {
            Append(current->item);
            current = current->next;
        }
    }

    ~LinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    T GetFirst() const {
        if (size == 0) throw std::out_of_range("IndexOutOfRange");
        return head->item;
    }

    T GetLast() const {
        if (size == 0) throw std::out_of_range("IndexOutOfRange");
        return tail->item;
    }

    T Get(size_t index) const {
        if (index >= size) throw std::out_of_range("IndexOutOfRange");
        
        Node* current = head;
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->item;
    }

    size_t GetLength() const {
        return size;
    }

    LinkedList<T>* GetSubList(size_t startIndex, size_t endIndex) const {
        if (startIndex >= size || endIndex >= size || startIndex > endIndex) {
            throw std::out_of_range("IndexOutOfRange");
        }
        
        LinkedList<T>* subList = new LinkedList<T>();
        Node* current = head;
        
        for (size_t i = 0; i <= endIndex; ++i) {
            if (i >= startIndex) {
                subList->Append(current->item);
            }
            current = current->next;
        }
        return subList;
    }

    void Append(T item) {
        Node* newNode = new Node(item);
        if (size == 0) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    void Prepend(T item) {
        Node* newNode = new Node(item);
        if (size == 0) {
            head = newNode;
            tail = newNode;
        } else {
            newNode->next = head;
            head = newNode;
        }
        size++;
    }

    void InsertAt(T item, size_t index) {
        if (index > size) throw std::out_of_range("IndexOutOfRange");
        
        if (index == 0) {
            Prepend(item);
            return;
        }
        if (index == size) {
            Append(item);
            return;
        }

        Node* newNode = new Node(item);
        Node* current = head;
        for (size_t i = 0; i < index - 1; ++i) {
            current = current->next;
        }
        
        newNode->next = current->next;
        current->next = newNode;
        size++;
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