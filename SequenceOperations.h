#ifndef SEQUENCE_OPERATIONS_H
#define SEQUENCE_OPERATIONS_H

#include "Sequence.h"
#include "ArraySequence.h"

template <class T, class U>
Sequence<U>* Map(const Sequence<T>* seq, U (*mapper)(T)) {
    ArraySequence<U>* result = new ArraySequence<U>();
    for (size_t i = 0; i < seq->GetLength(); ++i) {
        result->Append(mapper(seq->Get(i)));
    }
    return result;
}

template <class T>
Sequence<T>* Where(const Sequence<T>* seq, bool (*predicate)(T)) {
    ArraySequence<T>* result = new ArraySequence<T>();
    for (size_t i = 0; i < seq->GetLength(); ++i) {
        T item = seq->Get(i);
        if (predicate(item)) {
            result->Append(item);
        }
    }
    return result;
}

template <class T, class U>
U Reduce(const Sequence<T>* seq, U (*reducer)(U, T), U initialValue) {
    U result = initialValue;
    for (size_t i = 0; i < seq->GetLength(); ++i) {
        result = reducer(result, seq->Get(i));
    }
    return result;
}

#endif