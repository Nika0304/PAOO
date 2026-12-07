#include <stdexcept>
#include <utility>
#include <biblioteca/Raft.hpp>

namespace biblioteca {

// functii ajutatoare private

void Raft::elibereaza() {
    for (int i = 0; i < nr; i++)
        delete elemente[i];   // destructor virtual -> se sterge corect si Carte, si Revista
    delete[] elemente;        // vectorul de pointeri (alocat cu new[])
    elemente = nullptr;
    nr = 0;
    capacitate = 0;
}

void Raft::copiazaDin(const Raft& other) {
    nume = other.nume;
    capacitate = other.capacitate;
    nr = other.nr;
    elemente = new Publicatie*[capacitate];
    for (int i = 0; i < nr; i++)
        elemente[i] = other.elemente[i]->clone();   // DEEP copy: obiecte noi, cu tipul lor real
}

// constructor si destructor

Raft::Raft(const std::string& nume, int capacitate)
    : nume(nume), elemente(new Publicatie*[capacitate]), capacitate(capacitate), nr(0) {
    std::cout << "  Raft(" << nume << "): constructor\n";
}

Raft::~Raft() {
    std::cout << "  ~Raft(" << (nume.empty() ? "golit prin move" : nume) << "): "
              << nr << " publicatii de sters\n";
    elibereaza();
}

// copy

Raft::Raft(const Raft& other) {
    copiazaDin(other);
    std::cout << "  Raft(" << nume << "): COPY constructor\n";
}

Raft& Raft::operator=(const Raft& other) {
    std::cout << "  Raft: COPY assignment (" << other.nume << " -> " << nume << ")\n";
    if (this == &other) {   // protectie la r = r (Item 11)
        std::cout << "    self-assignment: nu facem nimic\n";
        return *this;
    }
    elibereaza();            // tinta avea deja publicatii: le stergem
    copiazaDin(other);       // si facem deep copy din sursa
    return *this;           // pentru r1 = r2 = r3 (Item 10)
}

// move

Raft::Raft(Raft&& other) noexcept
    : nume(std::move(other.nume)), elemente(other.elemente),
      capacitate(other.capacitate), nr(other.nr) {
    // "furam" vectorul; sursa ramane goala, dar valida (destructorul ei nu mai sterge nimic)
    other.elemente = nullptr;
    other.capacitate = 0;
    other.nr = 0;
    std::cout << "  Raft(" << nume << "): MOVE constructor\n";
}

Raft& Raft::operator=(Raft&& other) noexcept {
    std::cout << "  Raft: MOVE assignment\n";
    if (this != &other) {
        elibereaza();                 // intai eliberam ce aveam (altfel memory leak)
        nume = std::move(other.nume);
        elemente = other.elemente;    // preluam resursa
        capacitate = other.capacitate;
        nr = other.nr;
        other.elemente = nullptr;     // golim sursa
        other.capacitate = 0;
        other.nr = 0;
    }
    return *this;
}

// alti operatori

Raft& Raft::operator+=(const Publicatie& p) {
    if (nr == capacitate) {   // nu mai e loc: dublam capacitatea
        int nouaCapacitate = (capacitate == 0) ? 2 : capacitate * 2;
        Publicatie** nou = new Publicatie*[nouaCapacitate];
        for (int i = 0; i < nr; i++)
            nou[i] = elemente[i];   // mutam doar pointerii
        delete[] elemente;
        elemente = nou;
        capacitate = nouaCapacitate;
    }
    elemente[nr++] = p.clone();   // pastram o COPIE, cu tipul real
    return *this;                 // permite r += a; sau (r += a) += b;
}

Publicatie& Raft::operator[](int i) {
    if (i < 0 || i >= nr)
        throw std::out_of_range("index invalid pe raftul " + nume);
    return *elemente[i];
}

const Publicatie& Raft::operator[](int i) const {
    if (i < 0 || i >= nr)
        throw std::out_of_range("index invalid pe raftul " + nume);
    return *elemente[i];
}

bool Raft::operator==(const Raft& other) const {
    if (nr != other.nr)
        return false;
    for (int i = 0; i < nr; i++)
        if (elemente[i]->getTitlu() != other.elemente[i]->getTitlu())
            return false;
    return true;
}

bool Raft::operator!=(const Raft& other) const {
    return !(*this == other);   // refolosim ==
}

double Raft::valoareTotala() const {
    double total = 0;
    for (int i = 0; i < nr; i++)
        total += elemente[i]->pretImprumut();   // apel virtual
    return total;
}

std::ostream& operator<<(std::ostream& os, const Raft& r) {
    os << "Raftul \"" << r.nume << "\" (" << r.nr << " publicatii):\n";
    for (int i = 0; i < r.nr; i++) {
        os << "  " << i << ". ";
        r.elemente[i]->afiseaza();   // polimorfism: Carte::afiseaza sau Revista::afiseaza
    }
    return os;                       // pentru cout << r1 << r2
}

} // namespace biblioteca
