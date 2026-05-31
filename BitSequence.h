#ifndef BIT_SEQUENCE_H
#define BIT_SEQUENCE_H

#include "Sequence.h"
#include "ArraySequence.h"
#include "SequenceIterator.h"
#include <utility>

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
    ArraySequence<Bit> bits;

public:
    BitSequence() : bits() {}

    BitSequence(Bit* items, size_t count) : bits(items, count) {}

    BitSequence(const BitSequence& other) : bits(other.bits) {}

    BitSequence(BitSequence&& other) : bits(std::move(other.bits)) {}

    ~BitSequence() override {}

    Bit GetFirst() const override { return bits.GetFirst(); }
    Bit GetLast() const override { return bits.GetLast(); }
    Bit Get(size_t index) const override { return bits.Get(index); }
    size_t GetLength() const override { return bits.GetLength(); }

    Sequence<Bit>* GetSubsequence(size_t startIndex, size_t endIndex) const override {
        Sequence<Bit>* sub = bits.GetSubsequence(startIndex, endIndex);
        BitSequence* newBitSeq = new BitSequence();
        SequenceIterator<Bit>* it = sub->GetIterator();
        
        while (it->HasNext()) {
            newBitSeq->Append(it->Next());
        }
        
        delete it;
        delete sub;
        return newBitSeq;
    }

    Sequence<Bit>* Append(Bit item) override {
        bits.Append(item);
        return this;
    }

    Sequence<Bit>* Prepend(Bit item) override {
        bits.Prepend(item);
        return this;
    }

    Sequence<Bit>* InsertAt(Bit item, size_t index) override {
        bits.InsertAt(item, index);
        return this;
    }

    Sequence<Bit>* Concat(Sequence<Bit>* list) const override {
        BitSequence* newSeq = new BitSequence(*this);
        SequenceIterator<Bit>* it = list->GetIterator();
        
        while (it->HasNext()) {
            newSeq->Append(it->Next());
        }
        
        delete it;
        return newSeq;
    }

    BitSequence* And(const BitSequence* other) const {
        BitSequence* result = new BitSequence();
        SequenceIterator<Bit>* it1 = this->GetIterator();
        SequenceIterator<Bit>* it2 = other->GetIterator();
        
        while (it1->HasNext() || it2->HasNext()) {
            Bit bit1 = it1->HasNext() ? it1->Next() : Bit(0);
            Bit bit2 = it2->HasNext() ? it2->Next() : Bit(0);
            result->Append(bit1 & bit2);
        }
        
        delete it1;
        delete it2;
        return result;
    }

    BitSequence* Or(const BitSequence* other) const {
        BitSequence* result = new BitSequence();
        SequenceIterator<Bit>* it1 = this->GetIterator();
        SequenceIterator<Bit>* it2 = other->GetIterator();
        
        while (it1->HasNext() || it2->HasNext()) {
            Bit bit1 = it1->HasNext() ? it1->Next() : Bit(0);
            Bit bit2 = it2->HasNext() ? it2->Next() : Bit(0);
            result->Append(bit1 | bit2);
        }
        
        delete it1;
        delete it2;
        return result;
    }

    BitSequence* Xor(const BitSequence* other) const {
        BitSequence* result = new BitSequence();
        SequenceIterator<Bit>* it1 = this->GetIterator();
        SequenceIterator<Bit>* it2 = other->GetIterator();
        
        while (it1->HasNext() || it2->HasNext()) {
            Bit bit1 = it1->HasNext() ? it1->Next() : Bit(0);
            Bit bit2 = it2->HasNext() ? it2->Next() : Bit(0);
            result->Append(bit1 ^ bit2);
        }
        
        delete it1;
        delete it2;
        return result;
    }

    BitSequence* Not() const {
        BitSequence* result = new BitSequence();
        SequenceIterator<Bit>* it = this->GetIterator();
        
        while (it->HasNext()) {
            result->Append(~it->Next());
        }
        
        delete it;
        return result;
    }

    template <class U>
    Sequence<U>* ApplyMask(Sequence<U>* target) const {
        ArraySequence<U>* result = new ArraySequence<U>();
        SequenceIterator<Bit>* maskIt = this->GetIterator();
        SequenceIterator<U>* targetIt = target->GetIterator();
        
        while (maskIt->HasNext() && targetIt->HasNext()) {
            Bit m = maskIt->Next();
            U t = targetIt->Next();
            if (m.GetValue()) {
                result->Append(t);
            }
        }
        
        delete maskIt;
        delete targetIt;
        return result;
    }

    SequenceIterator<Bit>* GetIterator() const override {
        return bits.GetIterator();
    }
};

#endif