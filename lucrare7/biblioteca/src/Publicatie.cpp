#include <iostream>
#include <biblioteca/Publicatie.hpp>
#include <biblioteca/util.hpp>

namespace biblioteca {

Publicatie::Publicatie(const std::string& titlu, int an) : titlu(titlu), an(an) {}

Publicatie::~Publicatie() {
    // se apeleaza ULTIMUL, dupa destructorul subclasei
    std::cout << "    ~Publicatie(" << titlu << ")\n";
}

double Publicatie::pretImprumut() const {
    return 5.0;   // pret standard
}

void Publicatie::afiseaza() const {
    // tip() si pretImprumut() sunt virtuale: se apeleaza versiunea tipului REAL
    std::cout << "[" << tip() << "] " << titlu << " (" << an << "), imprumut: "
              << util::formatPret(pretImprumut()) << "\n";
}

} // namespace biblioteca
