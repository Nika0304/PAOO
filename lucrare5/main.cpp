#include <iostream>
#include "Document.h"
#include "DocumentNaiv.h"
#include "ClientPremium.h"

void item10()
{
    std::cout << "\n Item 10: operator= returneaza *this \n";

    Document a(1, "aaa");
    Document b(2, "bbb");
    Document c(3, "ccc");

    // a = b = c; se evalueaza ca a = (b = c);
    // merge doar pentru ca b = c intoarce o referinta la b
    std::cout << "\n a = b = c;\n";
    a = b = c;
    a.print();
    b.print();
    c.print();

    // la fel pentru += : putem inlantui
    std::cout << "\n (a += \"_x\") += \"_y\";\n";
    (a += "_x") += "_y";
    a.print();

    std::cout << "\n sfarsit item 10:\n";
}

void item11()
{
    std::cout << "\n Item 11: auto-atribuirea in operator= \n";

    std::cout << "\n -- varianta GRESITA (DocumentNaiv) --\n";
    DocumentNaiv naiv("date importante");
    naiv.print();
    DocumentNaiv& alias = naiv;   // auto-atribuirea apare de obicei prin alias-uri
    std::cout << " naiv = alias;  (de fapt naiv = naiv)\n";
    naiv = alias;
    naiv.print();

    std::cout << "\n -- varianta CORECTA (test de identitate + ordine buna) --\n";
    Document d(10, "date importante");
    Document& aliasD = d;
    d = aliasD;
    d.print();

    std::cout << "\n -- varianta CORECTA (copy and swap) --\n";
    Document e(20, "alt document");
    e.assignCopySwap(e);
    e.print();

    std::cout << "\n -- auto-atribuire prin vector (a[i] = a[j], cu i == j) --\n";
    Document* v[2] = { &d, &e };
    int i = 1, j = 1;
    *v[i] = *v[j];
    v[i]->print();

    std::cout << "\n sfarsit item 11:\n";
}

void item12()
{
    std::cout << "\n Item 12: copiaza toate partile unui obiect \n";

    std::cout << "\n -- varianta CORECTA --\n";
    ClientPremium p1("Ana", 1, 5);
    ClientPremium p2("Bogdan", 2, 1);

    std::cout << "\n copie prin copy constructor: ClientPremium p3(p1);\n";
    ClientPremium p3(p1);
    p3.print();

    std::cout << "\n atribuire: p2 = p1;\n";
    p2 = p1;
    p2.print();

    std::cout << "\n -- varianta GRESITA --\n";
    ClientPremiumGresit g1("Ana", 1, 5);
    ClientPremiumGresit g2("Bogdan", 2, 1);

    std::cout << "\n copie prin copy constructor: ClientPremiumGresit g3(g1);\n";
    ClientPremiumGresit g3(g1);
    g3.print();
    std::cout << "  ^ ar fi trebuit sa fie Ana, id=1\n";

    std::cout << "\n atribuire: g2 = g1;\n";
    g2 = g1;
    g2.print();
    std::cout << "  ^ priority s-a copiat, dar name si id au ramas ale lui Bogdan\n";

    std::cout << "\n sfarsit item 12:\n";
}

int main()
{
    item10();
    item11();
    item12();

    std::cout << "\nGata!\n";
    return 0;
}
