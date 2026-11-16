#include "Investitie.h"
#include <iostream>

int Investitie::alive = 0;

Investitie::Investitie(const std::string& name)
    : name(name)
{
    ++alive;
    std::cout << "  [Investitie " << name << "] creata   (in viata: " << alive << ")\n";
}

Investitie::~Investitie()
{
    --alive;
    std::cout << "  [Investitie " << name << "] distrusa (in viata: " << alive << ")\n";
}

std::string Investitie::getName() const { return name; }
int Investitie::getAlive() { return alive; }

Investitie* createInvestitie(const std::string& name)
{
    return new Investitie(name);
}
