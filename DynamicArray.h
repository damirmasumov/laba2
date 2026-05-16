#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdexcept>
#include <cstddef>

template <class T>
class DynamicArray {
private:
    T* items;
    size_t size;

public:
    DynamicArray(size_t size) {
        this->size = size;
        this->items = (size > 0) ? new T[size]() : nullptr;
    }

    DynamicArray(T* items, size_t count) {
        this->size = count;
        this->items = (count > 0) ? new T[count]() : nullptr;
        for (size_t i = 0; i < count; ++i) {
            this->items[i] = items[i];
        }
    }

    DynamicArray(const DynamicArray<T>& dynamicArray) {
        this->size = dynamicArray.size;
        this->items = (this->size > 0) ? new T[this->size]() : nullptr;
        for (size_t i = 0; i < this->size; ++i) {
            this->items[i] = dynamicArray.items[i];
        }
    }

    ~DynamicArray() {
        
        if (items != nullptr) {
            delete[] items;
        }
    }

    T Get(size_t index) const {
        if (index >= size) {
            throw std::out_of_range("IndexOutOfRange");
        }
        return items[index];
    }

    size_t GetSize() const {
        return size;
    }

    void Set(size_t index, T value) {
        if (index >= size) {
            throw std::out_of_range("IndexOutOfRange");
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

        if (items != nullptr) {
            delete[] items;
        }

        items = newItems;
        size = newSize;
    }
};

#endif