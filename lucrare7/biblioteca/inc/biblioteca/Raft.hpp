#pragma once

#include <iostream>
#include <string>
#include <biblioteca/Publicatie.hpp>

namespace biblioteca {

// Un raft tine publicatii de tipuri diferite (Carte, Revista) printr-un
// vector ALOCAT DINAMIC de pointeri Publicatie*.
// Pentru ca detine memorie pe heap, are nevoie de Rule of Five:
// destructor, copy constructor, copy assignment, move constructor, move assignment.
class Raft {
    std::string nume;
    Publicatie** elemente;   // vector dinamic de pointeri la clasa de baza
    int capacitate;
    int nr;                  // cate publicatii sunt efectiv pe raft

    void elibereaza();                    // sterge tot ce detine raftul
    void copiazaDin(const Raft& other);   // deep copy (folosit de copy ctor si copy assignment)

public:
    explicit Raft(const std::string& nume, int capacitate = 4);
    ~Raft();

    Raft(const Raft& other);                  // copy constructor
    Raft& operator=(const Raft& other);       // copy assignment operator
    Raft(Raft&& other) noexcept;              // move constructor
    Raft& operator=(Raft&& other) noexcept;   // move assignment operator

    // alti operatori supraincarcati
    Raft& operator+=(const Publicatie& p);    // adauga o copie a publicatiei
    Publicatie& operator[](int i);            // acces la element (cu verificare)
    const Publicatie& operator[](int i) const;
    bool operator==(const Raft& other) const; // acelasi numar de publicatii si aceleasi titluri
    bool operator!=(const Raft& other) const;

    // operator<< nu poate fi membru (in stanga e cout), deci e friend
    friend std::ostream& operator<<(std::ostream& os, const Raft& r);

    int size() const { return nr; }
    const std::string& getNume() const { return nume; }
    void setNume(const std::string& n) { nume = n; }
    double valoareTotala() const;
};

} // namespace biblioteca
