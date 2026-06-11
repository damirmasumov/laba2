#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>
#include "SequenceException.h"
#include <algorithm>

template <class T>
class DynamicArray {
private:
    T* items;
    size_t size;

public:
    DynamicArray(size_t size) : items((size > 0) ? new T[size]() : nullptr), size(size) {}
    
    DynamicArray(T* items, size_t count) : items((count > 0) ? new T[count]() : nullptr), size(count) {
        if (this->items != nullptr && items != nullptr && count > 0) {
            std::copy(items, items + count, this->items);
        }
    }

    DynamicArray(const DynamicArray<T>& dynamicArray) : items((dynamicArray.size > 0) ? new T[dynamicArray.size]() : nullptr), size(dynamicArray.size) {
        if (this->items != nullptr && items != nullptr && count > 0) {
            std::copy(items, items + count, this->items);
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

    DynamicArray<T>& Set(size_t index, T value) {
    if (index >= size) throw IndexOutOfRangeException(index, size);
    items[index] = value;
    return *this;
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