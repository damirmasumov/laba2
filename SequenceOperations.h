#ifndef SEQUENCE_OPERATIONS_H
#define SEQUENCE_OPERATIONS_H

#include "Sequence.h"
#include "ArraySequence.h"

template <class T, class U>
Sequence<U>* Map(Sequence<T>* seq, U (*mapFunc)(T)) {
    Sequence<U>* result = new ArraySequence<U>();
    SequenceIterator<T>* it = seq->GetIterator();
    
    while (it->HasNext()) {
        result->Append(mapFunc(it->Next()));
    }
    
    delete it;
    return result;
}

template <class T>
Sequence<T>* Where(Sequence<T>* seq, bool (*filterFunc)(T)) {
    Sequence<T>* result = new ArraySequence<T>();
    SequenceIterator<T>* it = seq->GetIterator();
    
    while (it->HasNext()) {
        T item = it->Next();
        if (filterFunc(item)) {
            result->Append(item);
        }
    }
    
    delete it;
    return result;
}

template <class T, class U>
U Reduce(Sequence<T>* seq, U (*reduceFunc)(U, T), U startValue) {
    U result = startValue;
    SequenceIterator<T>* it = seq->GetIterator();
    
    while (it->HasNext()) {
        result = reduceFunc(result, it->Next());
    }
    
    delete it;
    return result;
}

#endif