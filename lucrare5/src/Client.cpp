#include "Client.h"
#include <iostream>

Client::Client(const std::string& name, int id)
    : name(name), id(id)
{
    std::cout << "  [Client] constructor: " << name << "\n";
}

Client::Client(const Client& other)
{
    std::cout << "  [Client] copy constructor\n";
    copyFrom(other);
}

Client& Client::operator=(const Client& rhs)
{
    std::cout << "  [Client] operator=\n";
    if (this != &rhs)
        copyFrom(rhs);
    return *this;
}

// Item 12: copiem TOATE campurile. Daca adaugam un camp nou in clasa,
// trebuie adaugat si aici (compilatorul nu ne avertizeaza!).
void Client::copyFrom(const Client& other)
{
    name = other.name;
    id = other.id;
}

std::string Client::getName() const { return name; }
int Client::getId() const { return id; }
