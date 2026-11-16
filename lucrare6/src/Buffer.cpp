#include "Buffer.h"
#include <iostream>
#include <algorithm>

Buffer::Buffer(std::size_t size)
    : size(size), data(new int[size]())   // () -> toate elementele sunt 0
{
    std::cout << "  [Buffer] constructor, aloc " << size << " int-uri\n";
}

Buffer::Buffer(const Buffer& other)
    : size(other.size), data(new int[other.size])
{
    std::copy(other.data, other.data + size, data);
    std::cout << "  [Buffer] copy constructor (memorie NOUA, copiez continutul)\n";
}

// cu ce am invatat la Item 11: intai aloc si copiez, apoi sterg
Buffer& Buffer::operator=(const Buffer& rhs)
{
    std::cout << "  [Buffer] operator= (deep copy)\n";
    if (this == &rhs)
        return *this;

    int* nou = new int[rhs.size];
    std::copy(rhs.data, rhs.data + rhs.size, nou);
    delete[] data;

    data = nou;
    size = rhs.size;
    return *this;
}

Buffer::~Buffer()
{
    std::cout << "  [Buffer] destructor, eliberez memoria\n";
    delete[] data;
}

void Buffer::set(std::size_t index, int value)
{
    if (index < size)
        data[index] = value;
}

void Buffer::print(const char* nume) const
{
    std::cout << "  " << nume << " = [ ";
    for (std::size_t i = 0; i < size; ++i)
        std::cout << data[i] << " ";
    std::cout << "]\n";
}
