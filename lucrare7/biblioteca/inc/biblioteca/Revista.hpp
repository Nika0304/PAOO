#pragma once

#include <string>
#include <biblioteca/Publicatie.hpp>

namespace biblioteca {

// SUBCLASA 2: o revista are un numar de aparitie
class Revista : public Publicatie {
    int numar;

public:
    Revista(const std::string& titlu, int an, int numar);
    ~Revista() override;

    std::string tip() const override;
    Publicatie* clone() const override;
    // pretImprumut() NU e suprascris: Revista foloseste varianta din Publicatie

    void afiseaza() const override;
};

} // namespace biblioteca
