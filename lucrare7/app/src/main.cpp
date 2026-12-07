#include <iostream>
#include <stdexcept>
#include <utility>
#include <biblioteca/Carte.hpp>
#include <biblioteca/Revista.hpp>
#include <biblioteca/Raft.hpp>
#include <biblioteca/util.hpp>

//  NAMESPACES 

// namespace anonim: ce e aici se vede DOAR in fisierul main.cpp
namespace {
int nrDemonstratii = 0;
void demonstratie(const char* text) {
    ++nrDemonstratii;
    biblioteca::util::titluSectiune(std::to_string(nrDemonstratii) + ". " + text);   // nume complet, cu ::
}
}

// alias de namespace: un nume scurt pentru unul lung
namespace bu = biblioteca::util;

// using-declaration: aducem UN singur nume in scope-ul curent
using biblioteca::Raft;

int main() {
    // using-directive: aducem TOATE numele din namespace (doar in main)
    using namespace biblioteca;

    demonstratie("Mostenire, functii virtuale, clase abstracte, interfete");

    // Publicatie p("x", 2000);   // EROARE: Publicatie e abstracta (are functii virtuale pure)
    // IAfisabil a;               // EROARE: IAfisabil e interfata (doar functii pure)

    Carte c1("Ion", 1920, "Liviu Rebreanu", 450);
    Revista r1("Stiinta si Tehnica", 2024, 7);

    // pointeri la clasa de baza / la interfata, catre obiecte derivate
    IAfisabil* obiecte[] = { &c1, &r1 };
    for (IAfisabil* o : obiecte)
        o->afiseaza();   // dynamic binding: se apeleaza Carte::afiseaza / Revista::afiseaza

    Publicatie* p = &c1;
    std::cout << "Prin Publicatie*: tip = " << p->tip()
              << ", pret = " << bu::formatPret(p->pretImprumut()) << "\n";

    // destructor virtual: delete prin pointer la baza sterge si partea derivata
    std::cout << "delete prin Publicatie* (destructor virtual):\n";
    Publicatie* temp = new Revista("Temporara", 2025, 1);
    delete temp;   // ~Revista, apoi ~Publicatie

    demonstratie("Operatori supraincarcati: +=, [], ==, <<");

    Raft beletristica("Beletristica");
    beletristica += c1;   // operator+=
    (beletristica += Carte("Morometii", 1955, "Marin Preda", 400)) += r1;   // += returneaza Raft&, deci se poate inlantui
    std::cout << beletristica;   // operator<< (friend)

    std::cout << "beletristica[1] = ";
    beletristica[1].afiseaza();   // operator[]

    try {
        beletristica[10].afiseaza();
    } catch (const std::out_of_range& e) {
        std::cout << "Exceptie prinsa: " << e.what() << "\n";
    }
    std::cout << "Valoare totala imprumut: " << bu::formatPret(beletristica.valoareTotala()) << "\n";

    demonstratie("Copy constructor si COPY ASSIGNMENT operator");

    Raft copie = beletristica;   // COPY constructor (initializare, nu atribuire!)
    copie.setNume("Copie");
    std::cout << "copie == beletristica ? " << (copie == beletristica ? "da" : "nu") << "\n";

    Raft altRaft("Alt raft");
    altRaft += Revista("Historia", 2023, 12);
    altRaft = beletristica;      // COPY assignment: altRaft exista deja
    altRaft.setNume("Alt raft");  // operator= a copiat si numele; il punem inapoi
    altRaft[0].afiseaza();       // altRaft are propriile copii (deep copy)

    altRaft = altRaft;           // self-assignment: protejat de if (this != &other)

    demonstratie("Move constructor si MOVE ASSIGNMENT operator");

    Raft mutat = std::move(copie);   // MOVE constructor: "fura" vectorul din copie
    std::cout << "dupa move: mutat are " << mutat.size()
              << " publicatii, copie are " << copie.size() << "\n";

    Raft destinatie("Destinatie");
    destinatie += Revista("National Geographic", 2022, 3);
    destinatie = std::move(mutat);   // MOVE assignment: elibereaza ce avea, preia resursa
    std::cout << "dupa move assignment: destinatie are " << destinatie.size()
              << " publicatii, mutat are " << mutat.size() << "\n";

    destinatie = Raft("Temporar");   // un obiect temporar -> tot MOVE assignment

    demonstratie("Sfarsit: destructorii ruleaza in ordine inversa");
    return 0;
}
