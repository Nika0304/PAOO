#include "ClientPremium.h"
#include <iostream>

// varianta CORECTA

ClientPremium::ClientPremium(const std::string& name, int id, int priority)
    : Client(name, id), priority(priority)
{
    std::cout << "  [ClientPremium] constructor, prioritate " << priority << "\n";
}

// chemam explicit copy constructorul clasei de baza in lista de initializare
ClientPremium::ClientPremium(const ClientPremium& other)
    : Client(other),             // <-- copiaza name si id
      priority(other.priority)
{
    std::cout << "  [ClientPremium] copy constructor\n";
}

ClientPremium& ClientPremium::operator=(const ClientPremium& rhs)
{
    std::cout << "  [ClientPremium] operator=\n";
    Client::operator=(rhs);      // <-- atribuie partea de baza
    priority = rhs.priority;
    return *this;
}

int ClientPremium::getPriority() const { return priority; }

void ClientPremium::print() const
{
    std::cout << "  ClientPremium: name=" << getName() << " id=" << getId()
              << " priority=" << priority << "\n";
}

// varianta GRESITA

ClientPremiumGresit::ClientPremiumGresit(const std::string& name, int id, int priority)
    : Client(name, id), priority(priority)
{
    std::cout << "  [ClientPremiumGresit] constructor, prioritate " << priority << "\n";
}

// GRESIT: nu chemam Client(other), asa ca baza e construita cu
// constructorul implicit... dar Client nu are constructor implicit!
// Ca sa compileze, cel care a scris clasa a pus niste valori "default".
// Rezultat: copia are name si id gresite.
ClientPremiumGresit::ClientPremiumGresit(const ClientPremiumGresit& other)
    : Client("necunoscut", 0),
      priority(other.priority)
{
    std::cout << "  [ClientPremiumGresit] copy constructor (uita de baza!)\n";
}

// GRESIT: nu chemam Client::operator=(rhs), deci name si id raman cele vechi
ClientPremiumGresit& ClientPremiumGresit::operator=(const ClientPremiumGresit& rhs)
{
    std::cout << "  [ClientPremiumGresit] operator= (uita de baza!)\n";
    priority = rhs.priority;
    return *this;
}

void ClientPremiumGresit::print() const
{
    std::cout << "  ClientPremiumGresit: name=" << getName() << " id=" << getId()
              << " priority=" << priority << "\n";
}
