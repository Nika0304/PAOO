#ifndef DOCUMENT_NAIV_H
#define DOCUMENT_NAIV_H

#include <cstddef>

// Exemplu GRESIT pentru Item 11.
// operator= nu trateaza auto-atribuirea: sterge intai memoria proprie,
// iar daca rhs e chiar obiectul curent, pierde datele.
class DocumentNaiv {
private:
    std::size_t size;
    char* data;

public:
    explicit DocumentNaiv(const char* text);
    DocumentNaiv(const DocumentNaiv& other);
    ~DocumentNaiv();

    DocumentNaiv& operator=(const DocumentNaiv& rhs);

    void print() const;
};

#endif
