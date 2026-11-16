#include "Lock.h"
#include <iostream>

// LockGresit

LockGresit::LockGresit(Mutex* pm)
    : mutexPtr(pm)
{
    std::cout << "  [LockGresit] constructor\n";
    lock(mutexPtr);
}

LockGresit::~LockGresit()
{
    std::cout << "  [LockGresit] destructor\n";
    unlock(mutexPtr);   // si originalul si copia ajung aici -> unlock dublu
}

// LockNecopiabil

LockNecopiabil::LockNecopiabil(Mutex* pm)
    : mutexPtr(pm)
{
    std::cout << "  [LockNecopiabil] constructor\n";
    lock(mutexPtr);
}

LockNecopiabil::~LockNecopiabil()
{
    std::cout << "  [LockNecopiabil] destructor\n";
    unlock(mutexPtr);
}

// LockPartajat

// al doilea argument al shared_ptr = deleter-ul:
// cand contorul ajunge la 0, shared_ptr cheama unlock(pm) in loc de delete pm.
// (mutexul nu a fost alocat cu new, deci NU avem voie sa facem delete pe el)
LockPartajat::LockPartajat(Mutex* pm)
    : mutexPtr(pm, unlock)
{
    std::cout << "  [LockPartajat] constructor\n";
    lock(mutexPtr.get());
}

long LockPartajat::useCount() const
{
    return mutexPtr.use_count();
}

// LockMutabil

LockMutabil::LockMutabil(Mutex* pm)
    : mutexPtr(pm)
{
    std::cout << "  [LockMutabil] constructor\n";
    lock(mutexPtr);
}

// move constructor: "fur" pointerul si il las pe cel vechi gol (nullptr)
LockMutabil::LockMutabil(LockMutabil&& other) noexcept
    : mutexPtr(other.mutexPtr)
{
    other.mutexPtr = nullptr;
    std::cout << "  [LockMutabil] move constructor (proprietatea s-a mutat)\n";
}

LockMutabil::~LockMutabil()
{
    if (mutexPtr != nullptr) {
        std::cout << "  [LockMutabil] destructor - fac unlock\n";
        unlock(mutexPtr);
    } else {
        std::cout << "  [LockMutabil] destructor - obiect gol, nu fac nimic\n";
    }
}

bool LockMutabil::ownsMutex() const
{
    return mutexPtr != nullptr;
}
