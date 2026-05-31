#pragma once
#include <cstdio>


class SequenceException {
protected:
    char message[256]; 

public:
    SequenceException() {
        message[0] = '\0'; 
    }
    virtual ~SequenceException() = default;
    virtual const char* what() const {
        return message;
    }
};

class IndexOutOfRangeException : public SequenceException {
public:
    IndexOutOfRangeException(size_t invalid_index, size_t sequence_size) {
        size_t max_index = (sequence_size > 0) ? sequence_size - 1 : 0;
        std::snprintf(message, sizeof(message), 
                      "Неверный индекс %zu! Размер: %zu, макс: %zu", 
                      invalid_index, sequence_size, max_index);
    }
};
class EmptyCollectionException : public SequenceException {
public:
    EmptyCollectionException(const char* collection_name) {
        std::snprintf(message, sizeof(message), "Коллекция %s пуста", collection_name);
    }
};
class HttpException : public SequenceException {
public:
    HttpException(const char* detail) noexcept {
        std::snprintf(message, sizeof(message), "HTTP Error: %s", detail);
    }
};