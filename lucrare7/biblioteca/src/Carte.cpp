#include <iostream>
#include <biblioteca/Carte.hpp>

namespace biblioteca {

// constructorul bazei se apeleaza in lista de initializare
Carte::Carte(const std::string& titlu, int an, const std::string& autor, int pagini)
    : Publicatie(titlu, an), autor(autor), pagini(pagini) {}

Carte::~Carte() {
    std::cout << "    ~Carte(" << titlu << ")\n";
}

std::string Carte::tip() const {
    return "Carte";
}

Publicatie* Carte::clone() const {
    return new Carte(*this);   // copie cu tipul real (Carte), nu doar partea Publicatie
}

double Carte::pretImprumut() const {
    return 5.0 + pagini / 100.0;   // cartile groase costa mai mult
}

void Carte::afiseaza() const {
    Publicatie::afiseaza();   // refolosim afisarea din baza...
    std::cout << "        autor: " << autor << ", " << pagini << " pagini\n";   // ...si adaugam detaliile
}

} // namespace biblioteca
