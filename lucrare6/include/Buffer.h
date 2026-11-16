#ifndef BUFFER_H
#define BUFFER_H

#include <cstddef>

// Item 14 - Varianta 3: COPIEREA IN ADANCIME (deep copy)
// Clasa RAII care detine un vector de int pe heap.
// La copiere se copiaza si resursa: fiecare obiect are memoria lui.
class Buffer {
private:
    std::size_t size;
    int* data;

public:
    explicit Buffer(std::size_t size);
    Buffer(const Buffer& other);              // deep copy
    Buffer& operator=(const Buffer& rhs);     // deep copy
    ~Buffer();

    void set(std::size_t index, int value);
    void print(const char* nume) const;
};

#endif
