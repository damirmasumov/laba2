#ifndef IMMUTABLE_ARRAY_SEQUENCE_H
#define IMMUTABLE_ARRAY_SEQUENCE_H

#include "Sequence.h"
#include "DynamicArray.h"
#include "LinkedList.h"
#include <stdexcept>

template <class T>
class ImmutableArraySequence : public Sequence<T> {
private:
    DynamicArray<T>* array;
    ImmutableArraySequence(DynamicArray<T>* newArray) {
        this->array = newArray;
    }

public:
    ImmutableArraySequence() {
        array = new DynamicArray<T>(static_cast<size_t>(0));
    }

    ImmutableArraySequence(T* items, size_t count) {
        array = new DynamicArray<T>(items, count);
    }

    ImmutableArraySequence(const LinkedList<T>& list) {
        array = new DynamicArray<T>(list.GetLength());
        for (size_t i = 0; i < list.GetLength(); ++i) {
            array->Set(i, list.Get(i));
        }
    }

    ImmutableArraySequence(const ImmutableArraySequence<T>& seq) {
        array = new DynamicArray<T>(*seq.array);
    }

    ~ImmutableArraySequence() override {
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

    Sequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        if (startIndex > endIndex || endIndex >= array->GetSize()) {
            throw std::out_of_range("IndexOutOfRange");
        }
        
        DynamicArray<T>* subArray = new DynamicArray<T>(endIndex - startIndex + 1);
        for (size_t i = startIndex, j = 0; i <= endIndex; ++i, ++j) {
            subArray->Set(j, array->Get(i));
        }
        return new ImmutableArraySequence<T>(subArray);
    }

    size_t GetLength() const override {
        return array->GetSize();
    }
    Sequence<T>*Append(T item) override {
        DynamicArray<T>* newArray = new DynamicArray<T>(*this->array);
        newArray->Resize(newArray->GetSize() + 1);
        newArray->Set(newArray->GetSize() - 1, item);
        return new ImmutableArraySequence<T>(newArray);
    }

    Sequence<T>* Prepend(T item) override {
        size_t oldSize = array->GetSize();
        DynamicArray<T>* newArray = new DynamicArray<T>(oldSize + 1);
        
        newArray->Set(0, item);
        for (size_t i = 0; i < oldSize; ++i) {
            newArray->Set(i + 1, array->Get(i));
        }
        return new ImmutableArraySequence<T>(newArray);
    }

    Sequence<T>* InsertAt(T item, size_t index) override {
        size_t oldSize = array->GetSize();
        if (index > oldSize) throw std::out_of_range("IndexOutOfRange");

        DynamicArray<T>* newArray = new DynamicArray<T>(oldSize + 1);
        
        for (size_t i = 0; i < index; ++i) {
            newArray->Set(i, array->Get(i));
        }
        
        newArray->Set(index, item);
        
        for (size_t i = index; i < oldSize; ++i) {
            newArray->Set(i + 1, array->Get(i));
        }
        
        return new ImmutableArraySequence<T>(newArray);
    }

    Sequence<T>* Concat(Sequence<T>* list) const override {
        size_t currentSize = this->array->GetSize();
        DynamicArray<T>* newArray = new DynamicArray<T>(currentSize + list->GetLength());
        
        for (size_t i = 0; i < currentSize; ++i) {
            newArray->Set(i, this->array->Get(i));
        }
        
        for (size_t i = 0; i < list->GetLength(); ++i) {
            newArray->Set(currentSize + i, list->Get(i));
        }
        
        return new ImmutableArraySequence<T>(newArray);
    }
};

#endif