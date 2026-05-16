#ifndef ARRAY_SEQUENCE_H
#define ARRAY_SEQUENCE_H

#include "Sequence.h"
#include "DynamicArray.h"
#include "LinkedList.h"
#include <stdexcept>

template <class T>
class ArraySequence : public Sequence<T> {
private:
    DynamicArray<T>* array;

public:
    ArraySequence() {
        array = new DynamicArray<T>(static_cast<size_t>(0));
    }

    ArraySequence(T* items, size_t count) {
        array = new DynamicArray<T>(items, count);
    }

    ArraySequence(const LinkedList<T>& list) {
        array = new DynamicArray<T>(list.GetLength());
        for (size_t i = 0; i < list.GetLength(); ++i) {
            array->Set(i, list.Get(i));
        }
    }

    ArraySequence(const ArraySequence<T>& seq) {
        array = new DynamicArray<T>(*seq.array);
    }

    ~ArraySequence() override {
        delete array;
    }

    T GetFirst() const override {
        if (array->GetSize() == 0) throw std::out_of_range("IndexOutOfRange");
        return array->Get(0);
    }

    T GetLast() const override {
        if (array->GetSize() == 0) throw std::out_of_range("IndexOutOfRange");
        return array->Get(array->GetSize() - 1);
    }

    T Get(size_t index) const override {
        return array->Get(index);
    }

    ArraySequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        if (startIndex > endIndex || endIndex >= array->GetSize()) {
            throw std::out_of_range("IndexOutOfRange");
        }
        
        ArraySequence<T>* subSeq = new ArraySequence<T>();
        for (size_t i = startIndex; i <= endIndex; ++i) {
            subSeq->Append(array->Get(i));
        }
        return subSeq;
    }

    size_t GetLength() const override {
        return array->GetSize();
    }

    Sequence<T>* Append(T item) override {
        array->Resize(array->GetSize() + 1);
        array->Set(array->GetSize() - 1, item);
        return this;
    }

    Sequence<T>* Prepend(T item) override {
        size_t oldSize = array->GetSize();
        array->Resize(oldSize + 1);
        
        for (size_t i = oldSize; i > 0; --i) {
            array->Set(i, array->Get(i - 1));
        }
        
        array->Set(0, item);
        return this;
    }

    Sequence<T>* InsertAt(T item, size_t index) override {
        size_t oldSize = array->GetSize();
        if (index > oldSize) throw std::out_of_range("IndexOutOfRange");
        
        array->Resize(oldSize + 1);
        
        for (size_t i = oldSize; i > index; --i) {
            array->Set(i, array->Get(i - 1));
        }
        
        array->Set(index, item);
        return this;
    }

    Sequence<T>* Concat(Sequence<T>* list) const override {
        ArraySequence<T>* newSeq = new ArraySequence<T>(*this);
        for (size_t i = 0; i < list->GetLength(); ++i) {
            newSeq->Append(list->Get(i));
        }
        return newSeq;
    }
};

#endif