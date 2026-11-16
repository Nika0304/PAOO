#ifndef INVESTITIE_H
#define INVESTITIE_H

#include <string>

// Resursa folosita la Item 13: un obiect alocat dinamic pe heap.
// Tinem un contor static cu cate obiecte sunt "in viata",
// ca sa vedem clar daca avem memory leak.
class Investitie {
private:
    std::string name;
    static int alive;   // cate obiecte Investitie exista acum

public:
    explicit Investitie(const std::string& name);
    ~Investitie();

    std::string getName() const;
    static int getAlive();
};

// functie "fabrica" (factory) ca in carte: aloca pe heap si
// lasa apelantului responsabilitatea sa faca delete
Investitie* createInvestitie(const std::string& name);

#endif
