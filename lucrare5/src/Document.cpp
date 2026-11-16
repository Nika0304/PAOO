#include "Document.h"
#include <iostream>
#include <cstring>
#include <utility>

Document::Document(int id, const char* text)
    : id(id), size(std::strlen(text)), data(new char[size + 1])
{
    std::strcpy(data, text);
    std::cout << "  [Document " << id << "] constructor: \"" << data << "\"\n";
}

Document::Document(const Document& other)
    : id(other.id), size(other.size), data(new char[other.size + 1])
{
    std::strcpy(data, other.data);
    std::cout << "  [Document " << id << "] copy constructor\n";
}

Document::~Document()
{
    std::cout << "  [Document " << id << "] destructor\n";
    delete[] data;
}

// Item 10 + Item 11
// - returneaza Document& (adica *this) ca sa mearga a = b = c;
// - e sigur la auto-atribuire (a = a):
//     1) testul de identitate: daca this == &rhs nu facem nimic
//     2) ordinea instructiunilor: intai alocam si copiem, abia apoi
//        stergem memoria veche -> daca new arunca exceptie, obiectul
//        ramane neatins (exception safe)
Document& Document::operator=(const Document& rhs)
{
    std::cout << "  [Document " << id << "] operator= (din Document " << rhs.id << ")\n";

    if (this == &rhs) {
        std::cout << "    -> auto-atribuire detectata, nu fac nimic\n";
        return *this;
    }

    char* copie = new char[rhs.size + 1];   // 1. aloc memorie noua
    std::strcpy(copie, rhs.data);           // 2. copiez datele
    delete[] data;                          // 3. abia acum sterg ce aveam

    data = copie;
    size = rhs.size;
    id = rhs.id;

    return *this;   // Item 10
}

// Item 10: si operatorii compusi (+=) intorc *this
Document& Document::operator+=(const char* text)
{
    std::size_t sizeNou = size + std::strlen(text);
    char* nou = new char[sizeNou + 1];
    std::strcpy(nou, data);
    std::strcat(nou, text);

    delete[] data;
    data = nou;
    size = sizeNou;

    return *this;
}

void Document::swap(Document& other)
{
    std::swap(id, other.id);
    std::swap(size, other.size);
    std::swap(data, other.data);
}

// Item 11, a treia varianta: copy and swap
// facem o copie a lui rhs si schimbam continutul cu ea.
// Merge si la auto-atribuire fara niciun if, pentru ca lucram pe o copie.
// Copia (cu datele vechi ale lui *this) se distruge la iesirea din functie.
Document& Document::assignCopySwap(const Document& rhs)
{
    std::cout << "  [Document " << id << "] assign prin copy-and-swap\n";
    Document temp(rhs);
    swap(temp);
    return *this;
}

int Document::getId() const { return id; }
std::size_t Document::getSize() const { return size; }
const char* Document::getData() const { return data; }

void Document::print() const
{
    std::cout << "  Document id=" << id << " size=" << size << " data=\"" << data << "\"\n";
}
