#ifndef MUTEX_H
#define MUTEX_H

#include <string>

// Un mutex "de jucarie" pentru Item 14 (nu e un mutex real de thread-uri).
// Doar retine daca e blocat si afiseaza mesaje, ca sa vedem
// cand se face lock() si unlock().
// Daca se face unlock() pe un mutex deja deblocat, afiseaza EROARE
// (asta e bug-ul pe care il cautam la copierea gresita).
class Mutex {
private:
    std::string name;
    bool locked;

public:
    explicit Mutex(const std::string& name);

    void lock();
    void unlock();
    bool isLocked() const;
};

// functii libere, ca in carte: lock(Mutex*) / unlock(Mutex*)
void lock(Mutex* m);
void unlock(Mutex* m);

#endif
