#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>
#include "SequenceException.h"

template <class T>
class DynamicArray {
private:
    T* items;
    size_t size;

public:
    DynamicArray(size_t size) : items((size > 0) ? new T[size]() : nullptr), size(size) {}
    
    DynamicArray(T* items, size_t count) : items((count > 0) ? new T[count]() : nullptr), size(count) {
        for (size_t i = 0; i < count; ++i) {
            this->items[i] = items[i];
        }
    }

    DynamicArray(const DynamicArray<T>& dynamicArray) : items((dynamicArray.size > 0) ? new T[dynamicArray.size]() : nullptr), size(dynamicArray.size) {
        for (size_t i = 0; i < this->size; ++i) {
            this->items[i] = dynamicArray.items[i]; 
        }
    }

    DynamicArray(DynamicArray<T>&& other) : items(other.items), size(other.size) {
        other.items = nullptr;
        other.size = 0;
    }
    
    ~DynamicArray() {
        delete[] items;
    }

    T* begin() const {
        return items;
    }

    T* end() const {
        return items + size;
    }

    T Get(size_t index) const {
        if (index >= size) {
            throw IndexOutOfRangeException(index, size);
        }
        return items[index];
    }

    size_t GetSize() const {
        return size;
    }

    void Set(size_t index, T value) {
        if (index >= size) {
            throw IndexOutOfRangeException(index, size);
        }
        items[index] = value;
    }

    void Resize(size_t newSize) {
        if (newSize == size) return;

        T* newItems = (newSize > 0) ? new T[newSize]() : nullptr;
        size_t elementsToCopy = (newSize < size) ? newSize : size;

        for (size_t i = 0; i < elementsToCopy; ++i) {
            newItems[i] = items[i];
        }

        delete[] items;

        items = newItems;
        size = newSize;
    }
};

#endif