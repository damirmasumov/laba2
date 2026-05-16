#ifndef BIT_SEQUENCE_H
#define BIT_SEQUENCE_H

#include "Sequence.h"
#include "ArraySequence.h"
#include <stdexcept>
#include <algorithm>

class Bit {
private:
    bool value;

public:
    Bit() { value = false; }
    Bit(bool v) { value = v; }
    Bit(int v) { value = (v != 0); }

    bool GetValue() const { return value; }

    Bit operator&(const Bit& other) const { return Bit(this->value && other.value); }
    Bit operator|(const Bit& other) const { return Bit(this->value || other.value); }
    Bit operator^(const Bit& other) const { return Bit(this->value != other.value); }
    Bit operator~() const { return Bit(!this->value); }
    
    bool operator==(const Bit& other) const { return this->value == other.value; }
    bool operator!=(const Bit& other) const { return this->value != other.value; }
};

class BitSequence : public Sequence<Bit> {
private:
    ArraySequence<Bit>* bits;

public:
    BitSequence() {
        bits = new ArraySequence<Bit>();
    }

    BitSequence(Bit* items, size_t count) {
        bits = new ArraySequence<Bit>(items, count);
    }

    BitSequence(const BitSequence& other) {
        bits = new ArraySequence<Bit>(*other.bits);
    }

    ~BitSequence() override {
        delete bits;
    }

    Bit GetFirst() const override { return bits->GetFirst(); }
    Bit GetLast() const override { return bits->GetLast(); }
    Bit Get(size_t index) const override { return bits->Get(index); }
    size_t GetLength() const override { return bits->GetLength(); }

    Sequence<Bit>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        ArraySequence<Bit>* sub = static_cast<ArraySequence<Bit>*>(bits->GetSubsequence(startIndex, endIndex));
        BitSequence* newBitSeq = new BitSequence();
        for(size_t i = 0; i < sub->GetLength(); ++i) {
            newBitSeq->Append(sub->Get(i));
        }
        delete sub;
        return newBitSeq;
    }

    Sequence<Bit>* Append(Bit item) override {
        bits->Append(item);
        return this;
    }

    Sequence<Bit>* Prepend(Bit item) override {
        bits->Prepend(item);
        return this;
    }

    Sequence<Bit>* InsertAt(Bit item, size_t index) override {
        bits->InsertAt(item, index);
        return this;
    }

    Sequence<Bit>* Concat(Sequence<Bit>* list) const override {
        BitSequence* newSeq = new BitSequence(*this);
        for (size_t i = 0; i < list->GetLength(); ++i) {
            newSeq->Append(list->Get(i));
        }
        return newSeq;
    }

    BitSequence* And(const BitSequence* other) const {
        size_t maxSize = std::max(this->GetLength(), other->GetLength());
        BitSequence* result = new BitSequence();
        
        for (size_t i = 0; i < maxSize; ++i) {
            Bit bit1 = (i < this->GetLength()) ? this->Get(i) : Bit(0);
            Bit bit2 = (i < other->GetLength()) ? other->Get(i) : Bit(0);
            result->Append(bit1 & bit2);
        }
        return result;
    }

    BitSequence* Or(const BitSequence* other) const {
        size_t maxSize = std::max(this->GetLength(), other->GetLength());
        BitSequence* result = new BitSequence();
        
        for (size_t i = 0; i < maxSize; ++i) {
            Bit bit1 = (i < this->GetLength()) ? this->Get(i) : Bit(0);
            Bit bit2 = (i < other->GetLength()) ? other->Get(i) : Bit(0);
            result->Append(bit1 | bit2);
        }
        return result;
    }

    BitSequence* Xor(const BitSequence* other) const {
        size_t maxSize = std::max(this->GetLength(), other->GetLength());
        BitSequence* result = new BitSequence();
        
        for (size_t i = 0; i < maxSize; ++i) {
            Bit bit1 = (i < this->GetLength()) ? this->Get(i) : Bit(0);
            Bit bit2 = (i < other->GetLength()) ? other->Get(i) : Bit(0);
            result->Append(bit1 ^ bit2);
        }
        return result;
    }

    BitSequence* Not() const {
        BitSequence* result = new BitSequence();
        for (size_t i = 0; i < this->GetLength(); ++i) {
            result->Append(~this->Get(i));
        }
        return result;
    }

    // --- œ–»Ã≈Õ≈Õ»≈ Ã¿— » ---
    template <class U>
    Sequence<U>* ApplyMask(Sequence<U>* target) const {
        ArraySequence<U>* result = new ArraySequence<U>();
        size_t limit = std::min(this->GetLength(), target->GetLength());
        
        for (size_t i = 0; i < limit; ++i) {
            if (this->Get(i).GetValue() == true) {
                result->Append(target->Get(i));
            }
        }
        return result;
    }
};

#endif