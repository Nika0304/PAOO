#include "Mutex.h"
#include <iostream>

Mutex::Mutex(const std::string& name)
    : name(name), locked(false)
{
}

void Mutex::lock()
{
    if (locked)
        std::cout << "    !!! EROARE: mutex " << name << " era deja blocat\n";
    locked = true;
    std::cout << "    mutex " << name << " - LOCK\n";
}

void Mutex::unlock()
{
    if (!locked) {
        std::cout << "    EROARE: unlock pe mutex " << name << " care nu e blocat (unlock dublu)\n";
        return;
    }
    locked = false;
    std::cout << "    mutex " << name << " - UNLOCK\n";
}

bool Mutex::isLocked() const { return locked; }

void lock(Mutex* m) { m->lock(); }
void unlock(Mutex* m) { m->unlock(); }
