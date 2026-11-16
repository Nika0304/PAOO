#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
#include "Investitie.h"
#include "Mutex.h"
#include "Lock.h"
#include "Buffer.h"

//                      ITEM 13

// GRESIT: pointer simplu + delete manual.
// Daca iesim mai devreme din functie (return sau exceptie),
// nu mai ajungem la delete -> memory leak.
void functieGresita(bool eroare)
{
    Investitie* p = createInvestitie("A");

    if (eroare)
        throw std::runtime_error("ceva n-a mers");   // sare peste delete!

    std::cout << "  lucrez cu " << p->getName() << "\n";
    delete p;
}

// CORECT: resursa e pusa imediat intr-un obiect care o gestioneaza (RAII).
// Destructorul lui unique_ptr face delete orice ar fi: return normal sau exceptie.
void functieCorecta(bool eroare)
{
    std::unique_ptr<Investitie> p(createInvestitie("B"));

    if (eroare)
        throw std::runtime_error("ceva n-a mers");   // p se distruge oricum

    std::cout << "  lucrez cu " << p->getName() << "\n";
}   // aici nu scriem delete

void item13()
{
    std::cout << "\n Item 13: obiecte care gestioneaza resurse \n";

    std::cout << "\n -- GRESIT: pointer simplu, apare o exceptie --\n";
    try {
        functieGresita(true);
    } catch (const std::exception& e) {
        std::cout << "  exceptie prinsa: " << e.what() << "\n";
    }
    std::cout << "  Investitii ramase in memorie: " << Investitie::getAlive()
              << "  -- MEMORY LEAK (nimeni nu a facut delete)\n";

    std::cout << "\n -- CORECT: std::unique_ptr, aceeasi exceptie --\n";
    int inainte = Investitie::getAlive();
    try {
        functieCorecta(true);
    } catch (const std::exception& e) {
        std::cout << "  exceptie prinsa: " << e.what() << "\n";
    }
    std::cout << "  Investitii noi ramase: " << Investitie::getAlive() - inainte
              << "  -- nimic pierdut\n";

    std::cout << "\n -- unique_ptr: un singur proprietar, nu se poate copia --\n";
    {
        std::unique_ptr<Investitie> p1(createInvestitie("C"));
        // std::unique_ptr<Investitie> p2 = p1;          // EROARE de compilare
        std::unique_ptr<Investitie> p2 = std::move(p1);  // proprietatea se MUTA
        std::cout << "  dupa move: p1 este " << (p1 ? "plin" : "nullptr")
                  << ", p2 este " << (p2 ? "plin" : "nullptr") << "\n";
        std::cout << "  ies din bloc...\n";
    }

    std::cout << "\n -- shared_ptr: mai multi proprietari (numararea referintelor) --\n";
    {
        std::shared_ptr<Investitie> s1(createInvestitie("D"));
        std::cout << "  use_count = " << s1.use_count() << "\n";
        {
            std::shared_ptr<Investitie> s2 = s1;   // copiere permisa
            std::cout << "  dupa copiere use_count = " << s1.use_count() << "\n";
            std::cout << "  ies din blocul interior (s2 dispare)...\n";
        }
        std::cout << "  use_count = " << s1.use_count() << " (obiectul inca exista)\n";
        std::cout << "  ies din bloc (s1 dispare, era ultimul)...\n";
    }

    std::cout << "\n -- array pe heap: unique_ptr<int[]> face delete[] --\n";
    {
        std::unique_ptr<int[]> v(new int[5]);
        v[0] = 42;
        std::cout << "  v[0] = " << v[0] << " (se elibereaza singur cu delete[])\n";
    }
}

//                      ITEM 14

void item14()
{
    std::cout << "\n Item 14: copierea in clasele care gestioneaza resurse \n";

    std::cout << "\n -- GRESIT: copiere generata de compilator --\n";
    {
        Mutex m("M1");
        {
            LockGresit l1(&m);
            LockGresit l2(l1);   // copia are acelasi pointer
            std::cout << "  ies din bloc (se distrug l2 si l1)...\n";
        }
    }

    std::cout << "\n -- Varianta 1: copierea INTERZISA --\n";
    {
        Mutex m("M2");
        {
            LockNecopiabil l1(&m);
            // LockNecopiabil l2(l1);   // EROARE de compilare: functie stearsa
            std::cout << "  ies din bloc...\n";
        }
    }

    std::cout << "\n -- Varianta 2: NUMARAREA REFERINTELOR (shared_ptr + deleter) --\n";
    {
        Mutex m("M3");
        {
            LockPartajat l1(&m);
            std::cout << "  use_count = " << l1.useCount() << "\n";
            {
                LockPartajat l2(l1);   // copie: acelasi mutex, contor 2
                std::cout << "  dupa copiere use_count = " << l1.useCount() << "\n";
                std::cout << "  ies din blocul interior (l2 dispare, mutexul ramane blocat)...\n";
            }
            std::cout << "  use_count = " << l1.useCount()
                      << ", mutex blocat? " << (m.isLocked() ? "da" : "nu") << "\n";
            std::cout << "  ies din bloc (l1 dispare, era ultimul)...\n";
        }
        std::cout << "  mutex blocat? " << (m.isLocked() ? "da" : "nu") << "\n";
    }

    std::cout << "\n -- Varianta 3: COPIERE IN ADANCIME (Buffer) --\n";
    {
        Buffer b1(3);
        b1.set(0, 7);
        Buffer b2(b1);      // copie independenta
        b2.set(0, 99);      // modific doar copia
        b1.print("b1");
        b2.print("b2");
        std::cout << "  ies din bloc...\n";
    }

    std::cout << "\n -- Varianta 4: TRANSFERUL PROPRIETATII (move) --\n";
    {
        Mutex m("M4");
        {
            LockMutabil l1(&m);
            LockMutabil l2(std::move(l1));
            std::cout << "  l1 detine mutexul? " << (l1.ownsMutex() ? "da" : "nu")
                      << ", l2 detine mutexul? " << (l2.ownsMutex() ? "da" : "nu") << "\n";
            std::cout << "  ies din bloc...\n";
        }
    }
}

int main()
{
    item13();
    item14();

    std::cout << "\nGata!\n";
    return 0;
}
