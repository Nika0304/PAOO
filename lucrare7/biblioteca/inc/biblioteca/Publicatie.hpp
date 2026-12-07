#pragma once

#include <string>
#include <biblioteca/IAfisabil.hpp>

namespace biblioteca {

// CLASA DE BAZA ABSTRACTA pentru tot ce poate sta pe un raft.
// Implementeaza interfata IAfisabil, dar are si functii virtuale pure proprii,
// deci NU poate fi instantiata (nu putem scrie "Publicatie p;").
class Publicatie : public IAfisabil {
protected:
    // protected: clasele derivate (Carte, Revista) le pot folosi direct
    std::string titlu;
    int an;

public:
    Publicatie(const std::string& titlu, int an);
    virtual ~Publicatie();

    // functii virtuale PURE: fiecare subclasa trebuie sa le implementeze
    virtual std::string tip() const = 0;
    virtual Publicatie* clone() const = 0;   // "constructor virtual": copiaza obiectul cu tipul lui real

    // functie virtuala obisnuita (are implementare), subclasele o pot suprascrie
    virtual double pretImprumut() const;

    // afiseaza() vine din IAfisabil; aici dam o implementare comuna,
    // care apeleaza functiile virtuale de mai sus
    void afiseaza() const override;

    const std::string& getTitlu() const { return titlu; }
    int getAn() const { return an; }
};

} // namespace biblioteca
