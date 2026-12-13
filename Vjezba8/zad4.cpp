// Vjezba 8, zadatak 4: napisite klase Item, Book, Film, Member i Library iznad main.

#include <iostream>
#include <string>
#include <vector>

// ovdje napisite klase
class Item
{
    std::string naslov;

public:
    Item(const std::string& naslov) : naslov(naslov) {}

    virtual ~Item() = default;

    virtual void print() const
    {
        std::cout << naslov;
    }
};

class Book : public Item
{
    std::string autor;

public:
    Book(const std::string& naslov, const std::string& autor)
        : Item(naslov), autor(autor) {}

    void print() const override
    {
        Item::print();
        std::cout << " (" << autor << ")";
    }
};

class Film : public Item
{
    int trajanje;

public:
    Film(const std::string& naslov, int trajanje)
        : Item(naslov), trajanje(trajanje) {}

    void print() const override
    {
        Item::print();
        std::cout << " [" << trajanje << " min]";
    }
};

class Member
{
    friend class Library;
    std::string ime;
    std::vector<Item*> posudeno;

public:
    Member(const std::string& ime) : ime(ime) {}

    void print() const
    {
        std::cout << ime << ":";
        for (Item* item : posudeno) {
            std::cout << " ";
            item->print();
        }
        std::cout << '\n';
    }
};

class Library
{
    std::vector<Item*> primjerci;

public:
    void add(Item* item)
    {
        primjerci.push_back(item);
    }

    bool lend(std::size_t i, Member& clan)
    {
        if (i >= primjerci.size())
            return false;

        clan.posudeno.push_back(primjerci[i]);
        primjerci.erase(primjerci.begin() + i);
        return true;
    }

    bool take_back(Member& clan, std::size_t i)
    {
        if (i >= clan.posudeno.size())
            return false;

        primjerci.push_back(clan.posudeno[i]);
        clan.posudeno.erase(clan.posudeno.begin() + i);
        return true;
    }

    void print() const
    {
        std::cout << "knjiznica:";
        for (Item* item : primjerci) {
            std::cout << " ";
            item->print();
        }
        std::cout << '\n';
    }
};

int main()
{
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru", "Arthur C. Clarke");

    Library lib;
    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);
    lib.print();

    Member ana("Ana");
    lib.lend(1, ana);
    std::cout << lib.lend(5, ana) << '\n';
    lib.print();
    ana.print();

    lib.take_back(ana, 0);
    lib.print();
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    knjiznica: Dina (Frank Herbert) Dina [155 min] 2001: Odiseja u svemiru (Arthur C. Clarke)
    0
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke)
    Ana: Dina [155 min]
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke) Dina [155 min]
    Ana:
*/
