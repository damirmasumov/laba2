#ifndef LIST_SEQUENCE_H
#define LIST_SEQUENCE_H

#include "Sequence.h"
#include "LinkedList.h"
#include <stdexcept>

template <class T>
class ListSequence : public Sequence<T> {
private:
    LinkedList<T>* list;

public:
    ListSequence() {
        list = new LinkedList<T>();
    }

    ListSequence(T* items, size_t count) {
        list = new LinkedList<T>(items, count);
    }

    ListSequence(const LinkedList<T>& linkedList) {
        list = new LinkedList<T>(linkedList);
    }

    ListSequence(const ListSequence<T>& seq) {
        list = new LinkedList<T>(*seq.list);
    }

    ~ListSequence() override {
        delete list;
    }

    T GetFirst() const override {
        return list->GetFirst();
    }

    T GetLast() const override {
        return list->GetLast();
    }

    T Get(size_t index) const override {
        return list->Get(index);
    }

    ListSequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        if (startIndex > endIndex || endIndex >= list->GetLength()) {
            throw std::out_of_range("IndexOutOfRange");
        }
        
        ListSequence<T>* subSeq = new ListSequence<T>();
        for (size_t i = startIndex; i <= endIndex; ++i) {
            subSeq->Append(list->Get(i));
        }
        return subSeq;
    }

    size_t GetLength() const override {
        return list->GetLength();
    }

    Sequence<T>* Append(T item) override {
        list->Append(item);
        return this;
    }

    Sequence<T>* Prepend(T item) override {
        list->Prepend(item);
        return this;
    }

    Sequence<T>* InsertAt(T item, size_t index) override {
        list->InsertAt(item, index);
        return this;
    }

    Sequence<T>* Concat(Sequence<T>* otherSeq) const override {
        ListSequence<T>* newSeq = new ListSequence<T>(*this);
        for (size_t i = 0; i < otherSeq->GetLength(); ++i) {
            newSeq->Append(otherSeq->Get(i));
        }
        return newSeq;
    }
};

#endif