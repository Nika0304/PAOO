#pragma once

#include <string>
#include <biblioteca/Publicatie.hpp>

namespace biblioteca {

// SUBCLASA 1: o carte are in plus autor si numar de pagini
class Carte : public Publicatie {
    std::string autor;
    int pagini;

public:
    Carte(const std::string& titlu, int an, const std::string& autor, int pagini);
    ~Carte() override;

    // implementam functiile virtuale pure din Publicatie
    std::string tip() const override;
    Publicatie* clone() const override;

    // suprascriem functia virtuala (nu e obligatoriu, dar o facem)
    double pretImprumut() const override;
    void afiseaza() const override;
};

} // namespace biblioteca
