#ifndef CLIENT_PREMIUM_H
#define CLIENT_PREMIUM_H

#include "Client.h"

// Item 12 - varianta CORECTA
// copy constructorul si operator= copiaza si partea de baza (Client).
class ClientPremium : public Client {
private:
    int priority;

public:
    ClientPremium(const std::string& name, int id, int priority);
    ClientPremium(const ClientPremium& other);
    ClientPremium& operator=(const ClientPremium& rhs);

    int getPriority() const;
    void print() const;
};

// Item 12 - varianta GRESITA
// copiaza doar campul propriu (priority) si "uita" de partea de Client.
class ClientPremiumGresit : public Client {
private:
    int priority;

public:
    ClientPremiumGresit(const std::string& name, int id, int priority);
    ClientPremiumGresit(const ClientPremiumGresit& other);
    ClientPremiumGresit& operator=(const ClientPremiumGresit& rhs);

    void print() const;
};

#endif
