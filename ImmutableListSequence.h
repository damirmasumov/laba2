#ifndef IMMUTABLE_LIST_SEQUENCE_H
#define IMMUTABLE_LIST_SEQUENCE_H

#include <utility>
#include "Sequence.h"
#include "LinkedList.h"
#include "SequenceException.h"
#include "SequenceIterator.h"

template <class T>
class ImmutableListSequence : public Sequence<T> {
private:
    LinkedList<T> list;

    class ListIter : public SequenceIterator<T> {
    private:
        typename LinkedList<T>::Iterator it;
        typename LinkedList<T>::Iterator end;
    public:
        ListIter(typename LinkedList<T>::Iterator begin, typename LinkedList<T>::Iterator end_it) 
            : it(begin), end(end_it) {}
        
        bool HasNext() const override { 
            return it != end; 
        }
        
        T Next() override { 
            T val = *it;
            ++it;
            return val; 
        }
    };

public:
    ImmutableListSequence() : list() {}

    ImmutableListSequence(T* items, size_t count) : list(items, count) {}

    ImmutableListSequence(const LinkedList<T>& linkedList) : list(linkedList) {}

    ImmutableListSequence(const ImmutableListSequence<T>& seq) : list(seq.list) {}

    ImmutableListSequence(ImmutableListSequence<T>&& seq) : list(std::move(seq.list)) {}

    ~ImmutableListSequence() override {}

    T GetFirst() const override {
        return list.GetFirst();
    }

    T GetLast() const override {
        return list.GetLast();
    }

    T Get(size_t index) const override {
        return list.Get(index);
    }

    Sequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        size_t listLen = list.GetLength();
        if (startIndex > endIndex || endIndex >= listLen) {
            size_t badIndex = (endIndex >= listLen) ? endIndex : startIndex;
            throw IndexOutOfRangeException(badIndex, listLen);
        }
        
        LinkedList<T>* subListPtr = list.GetSubList(startIndex, endIndex);
        ImmutableListSequence<T>* result = new ImmutableListSequence<T>(*subListPtr);
        delete subListPtr; 
        return result;
    }

    size_t GetLength() const override {
        return list.GetLength();
    }

    Sequence<T>* Append(T item) override {
        LinkedList<T> newList(this->list);
        newList.Append(item);
        return new ImmutableListSequence<T>(newList);
    }

    Sequence<T>* Prepend(T item) override {
        LinkedList<T> newList(this->list);
        newList.Prepend(item);
        return new ImmutableListSequence<T>(newList);
    }

    Sequence<T>* InsertAt(T item, size_t index) override {
        size_t listLen = list.GetLength();
        if (index > listLen) {
            throw IndexOutOfRangeException(index, listLen + 1);
        }
        LinkedList<T> newList(this->list);
        newList.InsertAt(item, index);
        return new ImmutableListSequence<T>(newList);
    }

    Sequence<T>* Concat(Sequence<T>* other) const override {
        LinkedList<T> newList(this->list);
        SequenceIterator<T>* it = other->GetIterator();
        
        while (it->HasNext()) {
            newList.Append(it->Next());
        }
        
        delete it;
        return new ImmutableListSequence<T>(newList);
    }

    SequenceIterator<T>* GetIterator() const override {
        return new ListIter(list.begin(), list.end());
    }
};

#endif