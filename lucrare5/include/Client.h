#ifndef CLIENT_H
#define CLIENT_H

#include <string>

// Clasa de baza pentru Item 12.
class Client {
private:
    std::string name;
    int id;

public:
    Client(const std::string& name, int id);
    Client(const Client& other);
    Client& operator=(const Client& rhs);
    virtual ~Client() = default;

    std::string getName() const;
    int getId() const;

private:
    // Item 12: copy constructorul si operator= au cod comun.
    // NU chemam o functie din cealalta (operator= din copy ctor sau invers),
    // ci punem codul comun intr-o functie privata separata.
    void copyFrom(const Client& other);
};

#endif
