#ifndef IMMUTABLE_ARRAY_SEQUENCE_H
#define IMMUTABLE_ARRAY_SEQUENCE_H

#include <utility>
#include "Sequence.h"
#include "DynamicArray.h"
#include "LinkedList.h"
#include "SequenceException.h"
#include "SequenceIterator.h"

template <class T>
class ImmutableArraySequence : public Sequence<T> {
private:
    DynamicArray<T> array;
    
    ImmutableArraySequence(const DynamicArray<T>& newArray) : array(newArray) {}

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
    ImmutableArraySequence() : array(0) {}

    ImmutableArraySequence(T* items, size_t count) : array(items, count) {}

    ImmutableArraySequence(const LinkedList<T>& list) : array(list.GetLength()) {
        size_t i = 0;
        for (auto it = list.begin(); it != list.end(); ++it) {
            array.Set(i, *it);
            i++;
        }
    }

    ImmutableArraySequence(const ImmutableArraySequence<T>& seq) : array(seq.array) {}

    ~ImmutableArraySequence() override {}

    T GetFirst() const override {
        if (array.GetSize() == 0) {
            throw EmptyCollectionException("ImmutableArraySequence");
        }
        return array.Get(0);
    }

    T GetLast() const override {
        if (array.GetSize() == 0) {
            throw EmptyCollectionException("ImmutableArraySequence");
        }
        return array.Get(array.GetSize() - 1);
    }

    T Get(size_t index) const override {
        if (index >= array.GetSize()) {
            throw IndexOutOfRangeException(index, array.GetSize());
        }
        return array.Get(index);
    }

    Sequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        size_t currentSize = array.GetSize();
        if (startIndex > endIndex || endIndex >= currentSize) {
            size_t badIndex = (endIndex >= currentSize) ? endIndex : startIndex;
            throw IndexOutOfRangeException(badIndex, currentSize);
        }
        
        DynamicArray<T> subArray(endIndex - startIndex + 1);
        for (size_t i = startIndex, j = 0; i <= endIndex; ++i, ++j) {
            subArray.Set(j, array.Get(i));
        }
        return new ImmutableArraySequence<T>(subArray);
    }

    size_t GetLength() const override {
        return array.GetSize();
    }
    
    Sequence<T>* Append(T item) override {
        DynamicArray<T> newArray(this->array);
        newArray.Resize(newArray.GetSize() + 1);
        newArray.Set(newArray.GetSize() - 1, item);
        return new ImmutableArraySequence<T>(newArray);
    }

    Sequence<T>* Prepend(T item) override {
        size_t oldSize = array.GetSize();
        DynamicArray<T> newArray(oldSize + 1);
        
        newArray.Set(0, item);
        for (size_t i = 0; i < oldSize; ++i) {
            newArray.Set(i + 1, array.Get(i));
        }
        return new ImmutableArraySequence<T>(newArray);
    }

    Sequence<T>* InsertAt(T item, size_t index) override {
        size_t oldSize = array.GetSize();
        if (index > oldSize) {
            throw IndexOutOfRangeException(index, oldSize + 1);
        }

        DynamicArray<T> newArray(oldSize + 1);
        
        for (size_t i = 0; i < index; ++i) {
            newArray.Set(i, array.Get(i));
        }
        
        newArray.Set(index, item);
        
        for (size_t i = index; i < oldSize; ++i) {
            newArray.Set(i + 1, array.Get(i));
        }
        
        return new ImmutableArraySequence<T>(newArray);
    }

    Sequence<T>* Concat(Sequence<T>* list) const override {
        size_t currentSize = this->array.GetSize();
        size_t listLen = list->GetLength();
        DynamicArray<T> newArray(currentSize + listLen);
        
        for (size_t i = 0; i < currentSize; ++i) {
            newArray.Set(i, this->array.Get(i));
        }
        
        SequenceIterator<T>* it = list->GetIterator();
        size_t insertIndex = currentSize;
        while (it->HasNext()) {
            newArray.Set(insertIndex++, it->Next());
        }
        delete it;
        
        return new ImmutableArraySequence<T>(newArray);
    }

    SequenceIterator<T>* GetIterator() const override {
        return new ArrIterator(array);
    }
};

#endif