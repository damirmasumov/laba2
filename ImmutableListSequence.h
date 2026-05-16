#ifndef IMMUTABLE_LIST_SEQUENCE_H
#define IMMUTABLE_LIST_SEQUENCE_H

#include "Sequence.h"
#include "LinkedList.h"
#include <stdexcept>

template <class T>
class ImmutableListSequence : public Sequence<T> {
private:
    LinkedList<T>* list;

    ImmutableListSequence(LinkedList<T>* newList) {
        this->list = newList;
    }

public:
    ImmutableListSequence() {
        this->list = new LinkedList<T>();
    }

    ImmutableListSequence(T* items, size_t count) {
        this->list = new LinkedList<T>(items, count);
    }

    ImmutableListSequence(const LinkedList<T>& linkedList) {
        this->list = new LinkedList<T>(linkedList);
    }

    ImmutableListSequence(const ImmutableListSequence<T>& seq) {
        this->list = new LinkedList<T>(*seq.list);
    }

    ~ImmutableListSequence() override {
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

    Sequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        LinkedList<T>* subList = list->GetSubList(startIndex, endIndex);
        return new ImmutableListSequence<T>(subList);
    }

    size_t GetLength() const override {
        return list->GetLength();
    }

    Sequence<T>* Append(T item) override {
        LinkedList<T>* newList = new LinkedList<T>(*this->list);
        newList->Append(item);
        return new ImmutableListSequence<T>(newList);
    }

    Sequence<T>* Prepend(T item) override {
        LinkedList<T>* newList = new LinkedList<T>(*this->list);
        newList->Prepend(item);
        return new ImmutableListSequence<T>(newList);
    }

    Sequence<T>* InsertAt(T item, size_t index) override {
        LinkedList<T>* newList = new LinkedList<T>(*this->list);
        newList->InsertAt(item, index);
        return new ImmutableListSequence<T>(newList);
    }

    Sequence<T>* Concat(Sequence<T>* other) const override {
        LinkedList<T>* newList = new LinkedList<T>(*this->list);
        for (size_t i = 0; i < other->GetLength(); ++i) {
            newList->Append(other->Get(i));
        }
        return new ImmutableListSequence<T>(newList);
    }
};

#endif