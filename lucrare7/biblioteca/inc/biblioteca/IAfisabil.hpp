#pragma once

namespace biblioteca {

// INTERFATA: in C++ nu exista cuvantul "interface", asa ca facem o clasa
// care are DOAR functii virtuale pure (si destructor virtual).
// Orice clasa care o mosteneste promite ca stie sa se afiseze.
class IAfisabil {
public:
    virtual void afiseaza() const = 0;   // functie virtuala pura ("= 0")
    virtual ~IAfisabil() = default;      // destructor virtual: stergem corect prin IAfisabil*
};

} // namespace biblioteca
