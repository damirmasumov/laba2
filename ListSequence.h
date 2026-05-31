#ifndef LIST_SEQUENCE_H
#define LIST_SEQUENCE_H

#include <utility>
#include "Sequence.h"
#include "LinkedList.h"
#include "SequenceException.h"
#include "SequenceIterator.h"

template <class T>
class ListSequence : public Sequence<T> {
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
    ListSequence() : list() {}

    ListSequence(T* items, size_t count) : list(items, count) {}

    ListSequence(const LinkedList<T>& linkedList) : list(linkedList) {}

    ListSequence(const ListSequence<T>& seq) : list(seq.list) {}

    ListSequence(ListSequence<T>&& seq) : list(std::move(seq.list)) {}

    ~ListSequence() override {}

    T GetFirst() const override {
        return list.GetFirst();
    }

    T GetLast() const override {
        return list.GetLast();
    }

    T Get(size_t index) const override {
        return list.Get(index);
    }

    ListSequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        size_t listLen = list.GetLength();
        if (startIndex > endIndex || endIndex >= listLen) {
            size_t badIndex = (endIndex >= listLen) ? endIndex : startIndex;
            throw IndexOutOfRangeException(badIndex, listLen);
        }
        
        LinkedList<T>* subListPtr = list.GetSubList(startIndex, endIndex);
        ListSequence<T>* result = new ListSequence<T>(*subListPtr);
        delete subListPtr; 
        return result;
    }

    size_t GetLength() const override {
        return list.GetLength();
    }

    Sequence<T>* Append(T item) override {
        list.Append(item);
        return this;
    }

    Sequence<T>* Prepend(T item) override {
        list.Prepend(item);
        return this;
    }

    Sequence<T>* InsertAt(T item, size_t index) override {
        list.InsertAt(item, index);
        return this;
    }

    Sequence<T>* Concat(Sequence<T>* otherSeq) const override {
        ListSequence<T>* newSeq = new ListSequence<T>(*this);
        SequenceIterator<T>* it = otherSeq->GetIterator();
        
        while (it->HasNext()) {
            newSeq->Append(it->Next());
        }
        
        delete it;
        return newSeq;
    }

    SequenceIterator<T>* GetIterator() const override {
        return new ListIter(list.begin(), list.end());
    }
};

#endif