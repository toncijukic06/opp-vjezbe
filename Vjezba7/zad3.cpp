// Vjezba 7, zadatak 3: kopirajte klasu IntStack iz vjezbe 6 iznad main i dopunite je.

#include <iostream>
#include <utility>

// ovdje napisite klasu IntStack
class IntStack
{
    int* niz = nullptr;
    int broj = 0;
    int kapacitet = 0;

public:
    IntStack() = default;

    ~IntStack()
    {
        delete[] niz;
    }

    IntStack(const IntStack& drugi)
    {
        std::cout << "copy konstruktor\n";
        broj = kapacitet = drugi.broj;
        niz = new int[kapacitet];
        for (int i = 0; i < broj; ++i)
            niz[i] = drugi.niz[i];
    }

    IntStack& operator=(const IntStack& drugi)
    {
        std::cout << "copy assignment\n";
        if (this == &drugi)
            return *this;

        int* novi = new int[drugi.broj];
        for (int i = 0; i < drugi.broj; ++i)
            novi[i] = drugi.niz[i];

        delete[] niz;
        niz = novi;
        broj = kapacitet = drugi.broj;
        return *this;
    }

    IntStack(IntStack&& drugi) noexcept
    {
        std::cout << "move konstruktor\n";
        niz = drugi.niz;
        broj = drugi.broj;
        kapacitet = drugi.kapacitet;
        drugi.niz = nullptr;
        drugi.broj = drugi.kapacitet = 0;
    }

    IntStack& operator=(IntStack&& drugi) noexcept
    {
        std::cout << "move assignment\n";
        if (this == &drugi)
            return *this;

        delete[] niz;
        niz = drugi.niz;
        broj = drugi.broj;
        kapacitet = drugi.kapacitet;
        drugi.niz = nullptr;
        drugi.broj = drugi.kapacitet = 0;
        return *this;
    }

    void push(int vrijednost)
    {
        if (broj == kapacitet) {
            int noviKapacitet = kapacitet == 0 ? 1 : kapacitet * 2;
            int* novi = new int[noviKapacitet];
            for (int i = 0; i < broj; ++i)
                novi[i] = niz[i];
            delete[] niz;
            niz = novi;
            kapacitet = noviKapacitet;
        }
        niz[broj++] = vrijednost;
    }

    int size() const
    {
        return broj;
    }

    int top() const
    {
        return niz[broj - 1];
    }
};

int main()
{
    IntStack a;
    a.push(10);
    a.push(20);
    a.push(30);

    IntStack b = a;              // ispis: copy konstruktor
    b = a;                       // ispis: copy assignment
    IntStack c = std::move(a);   // ispis: move konstruktor
    b = std::move(c);            // ispis: move assignment

    std::cout << a.size() << ' ' << c.size() << ' ' << b.size() << ' ' << b.top() << '\n';
    return 0;
}

/*
Ocekivani ispis:

    copy konstruktor
    copy assignment
    move konstruktor
    move assignment
    0 0 3 30
*/
