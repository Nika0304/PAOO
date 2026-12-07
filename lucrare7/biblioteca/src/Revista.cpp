#include <iostream>
#include <biblioteca/Revista.hpp>

namespace biblioteca {

Revista::Revista(const std::string& titlu, int an, int numar)
    : Publicatie(titlu, an), numar(numar) {}

Revista::~Revista() {
    std::cout << "    ~Revista(" << titlu << ")\n";
}

std::string Revista::tip() const {
    return "Revista";
}

Publicatie* Revista::clone() const {
    return new Revista(*this);
}

void Revista::afiseaza() const {
    Publicatie::afiseaza();
    std::cout << "        numarul " << numar << "\n";
}

} // namespace biblioteca
