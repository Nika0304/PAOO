#ifndef LOCK_H
#define LOCK_H

#include <memory>
#include "Mutex.h"

// Item 14: clase RAII care blocheaza un mutex in constructor
// si il deblocheaza in destructor.
// Intrebarea e: ce facem cand cineva COPIAZA un astfel de obiect?

// GRESIT: lasam compilatorul sa genereze copierea.
// Copia are acelasi pointer -> ambele obiecte fac unlock in destructor.
class LockGresit {
private:
    Mutex* mutexPtr;

public:
    explicit LockGresit(Mutex* pm);
    ~LockGresit();
    // copy constructor si operator= generate automat (copiaza pointerul)
};

// Varianta 1: INTERZICEM copierea (= delete)
class LockNecopiabil {
private:
    Mutex* mutexPtr;

public:
    explicit LockNecopiabil(Mutex* pm);
    ~LockNecopiabil();

    LockNecopiabil(const LockNecopiabil&) = delete;
    LockNecopiabil& operator=(const LockNecopiabil&) = delete;
};

// Varianta 2: NUMARAREA REFERINTELOR (reference counting)
// cu std::shared_ptr si un "deleter" propriu care face unlock
// in loc de delete. Mutexul se deblocheaza cand dispare ULTIMA copie.
class LockPartajat {
private:
    std::shared_ptr<Mutex> mutexPtr;

public:
    explicit LockPartajat(Mutex* pm);
    // nu scriem destructor: shared_ptr cheama singur deleter-ul (unlock)
    // copierea generata de compilator copiaza shared_ptr-ul -> contorul creste

    long useCount() const;
};

// Varianta 4: TRANSFERUL PROPRIETATII (ca la std::unique_ptr)
// copierea e interzisa, dar mutarea (move) e permisa:
// obiectul nou preia mutexul, cel vechi ramane "gol".
// (varianta 3, copierea in adancime, e in Buffer.h)
class LockMutabil {
private:
    Mutex* mutexPtr;

public:
    explicit LockMutabil(Mutex* pm);
    ~LockMutabil();

    LockMutabil(const LockMutabil&) = delete;
    LockMutabil& operator=(const LockMutabil&) = delete;

    LockMutabil(LockMutabil&& other) noexcept;   // move constructor
    bool ownsMutex() const;
};

#endif
