#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <cstddef>

// Clasa Document detine o resursa pe heap (un sir de caractere).
// O folosim pentru Item 10 si Item 11.
class Document {
private:
    int id;
    std::size_t size;
    char* data;   // memorie alocata dinamic -> trebuie gestionata in operator=

public:
    Document(int id, const char* text);
    Document(const Document& other);             // copy constructor
    ~Document();

    // Item 10: operator= intoarce o referinta la *this
    Document& operator=(const Document& rhs);

    // Item 10 se aplica si la +=, -=, *= etc.
    Document& operator+=(const char* text);

    // Item 11: varianta "copy and swap" (alternativa la operator=)
    Document& assignCopySwap(const Document& rhs);
    void swap(Document& other);

    int getId() const;
    std::size_t getSize() const;
    const char* getData() const;
    void print() const;
};

#endif
