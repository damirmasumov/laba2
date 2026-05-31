#ifndef ARRAY_SEQUENCE_H
#define ARRAY_SEQUENCE_H

#include "Sequence.h"
#include "DynamicArray.h"
#include "LinkedList.h"
#include "SequenceException.h"
#include "SequenceIterator.h"

template <class T>
class ArraySequence : public Sequence<T> {
private:
    DynamicArray<T> array;

    class ArrIterator : public SequenceIterator<T> {
    private:
        const DynamicArray<T>& arr;
        size_t current;
    public:
        ArrIterator(const DynamicArray<T>& a) : arr(a), current(0) {}
        
        bool HasNext() const override { 
            return current < arr.GetSize(); 
        }
        
        T Next() override { 
            return arr.Get(current++); 
        }
    };

public:
    ArraySequence() : array(0) {}

    ArraySequence(T* items, size_t count) : array(items, count) {}

    ArraySequence(const LinkedList<T>& list) : array(list.GetLength()) {
        size_t i = 0;
        for (auto it = list.begin(); it != list.end(); ++it) {
            array.Set(i, *it);
            i++;
        }
    }

    ArraySequence(const ArraySequence<T>& seq) : array(seq.array) {}

    ArraySequence(ArraySequence<T>&& seq) : array(std::move(seq.array)) {}

    ~ArraySequence() override {}

    T GetFirst() const override {
        if (array.GetSize() == 0) {
            throw EmptyCollectionException("ArraySequence");
        }
        return array.Get(0);
    }

    T GetLast() const override {
        if (array.GetSize() == 0) {
            throw EmptyCollectionException("ArraySequence");
        }
        return array.Get(array.GetSize() - 1);
    }

    T Get(size_t index) const override {
        if (index >= array.GetSize()) {
            throw IndexOutOfRangeException(index, array.GetSize());
        }
        return array.Get(index);
    }

    ArraySequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        size_t currentSize = array.GetSize();
        if (startIndex > endIndex || endIndex >= currentSize) {
            size_t badIndex = (endIndex >= currentSize) ? endIndex : startIndex;
            throw IndexOutOfRangeException(badIndex, currentSize);
        }
        
        ArraySequence<T>* subSeq = new ArraySequence<T>();
        for (size_t i = startIndex; i <= endIndex; ++i) {
            subSeq->Append(array.Get(i));
        }
        return subSeq;
    }

    size_t GetLength() const override {
        return array.GetSize();
    }

    Sequence<T>* Append(T item) override {
        array.Resize(array.GetSize() + 1);
        array.Set(array.GetSize() - 1, item);
        return this;
    }

    Sequence<T>* Prepend(T item) override {
        size_t oldSize = array.GetSize();
        array.Resize(oldSize + 1);
        
        for (size_t i = oldSize; i > 0; --i) {
            array.Set(i, array.Get(i - 1));
        }
        
        array.Set(0, item);
        return this;
    }

    Sequence<T>* InsertAt(T item, size_t index) override {
        size_t oldSize = array.GetSize();
        if (index > oldSize) {
            throw IndexOutOfRangeException(index, oldSize + 1); 
        }
        
        array.Resize(oldSize + 1);
        
        for (size_t i = oldSize; i > index; --i) {
            array.Set(i, array.Get(i - 1));
        }
        
        array.Set(index, item);
        return this;
    }

    Sequence<T>* Concat(Sequence<T>* list) const override {
        ArraySequence<T>* newSeq = new ArraySequence<T>(*this);
        SequenceIterator<T>* it = list->GetIterator();
        
        while (it->HasNext()) {
            newSeq->Append(it->Next());
        }
        
        delete it;
        return newSeq;
    }

    SequenceIterator<T>* GetIterator() const override {
        return new ArrIterator(array);
    }
};

#endif