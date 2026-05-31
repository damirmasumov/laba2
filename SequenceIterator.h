#ifndef SEQUENCE_ITERATOR_H
#define SEQUENCE_ITERATOR_H

template <class T>
class SequenceIterator {
public:
    virtual ~SequenceIterator() = default;
    virtual bool HasNext() const = 0;
    virtual T Next() = 0;
};

#endif