#include "DocumentNaiv.h"
#include <iostream>
#include <cstring>

DocumentNaiv::DocumentNaiv(const char* text)
    : size(std::strlen(text)), data(new char[size + 1])
{
    std::strcpy(data, text);
}

DocumentNaiv::DocumentNaiv(const DocumentNaiv& other)
    : size(other.size), data(new char[other.size + 1])
{
    std::strcpy(data, other.data);
}

DocumentNaiv::~DocumentNaiv()
{
    delete[] data;
}

// GRESIT (Item 11): fara test de identitate si cu ordinea gresita.
// La a = a:  delete[] data sterge si rhs.data (e aceeasi memorie!),
// apoi incercam sa copiem din ceva ce nu mai exista.
//
// In cartea originala codul ar folosi memorie deja eliberata
// (undefined behavior). Aici punem data = nullptr dupa delete ca sa
// vedem problema "frumos", fara crash: obiectul ramane fara date.
DocumentNaiv& DocumentNaiv::operator=(const DocumentNaiv& rhs)
{
    delete[] data;          // daca this == &rhs, am sters si datele lui rhs
    data = nullptr;

    size = rhs.size;
    if (rhs.data != nullptr) {          // la auto-atribuire rhs.data e deja nullptr
        data = new char[size + 1];
        std::strcpy(data, rhs.data);
    }

    return *this;
}

void DocumentNaiv::print() const
{
    if (data == nullptr)
        std::cout << "  DocumentNaiv: data = nullptr  <-- datele s-au pierdut!\n";
    else
        std::cout << "  DocumentNaiv: data=\"" << data << "\"\n";
}
