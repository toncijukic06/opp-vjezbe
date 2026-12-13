// Vjezba 7, zadatak 2: napisite klasu Money i operatore iznad main.
// Datoteka racun.txt mora biti u mapi iz koje se program pokrece.

#include <fstream>
#include <iostream>
#include <string>

// ovdje napisite klasu Money i operatore
class Money
{
    int cents;

public:
    Money(int euros = 0, int cents = 0) : cents(euros * 100 + cents) {}

    Money& operator+=(const Money& r)
    {
        cents += r.cents;
        return *this;
    }

    bool operator<(const Money& r) const
    {
        return cents < r.cents;
    }

    friend std::ostream& operator<<(std::ostream& os, const Money& m)
    {
        long long amount = m.cents;
        if (amount < 0) {
            os << '-';
            amount = -amount;
        }
        os << amount / 100 << '.';
        if (amount % 100 < 10)
            os << '0';
        return os << amount % 100 << " EUR";
    }
};

Money operator+(Money l, const Money& r)
{
    l += r;
    return l;
}

std::istream& operator>>(std::istream& in, Money& m)
{
    int euros, cents;
    char znak;
    if (in >> euros >> znak >> cents) {
        if (znak != '.')
            in.setstate(std::ios::failbit);
        else
            m = Money(euros, euros < 0 ? -cents : cents);
    }
    return in;
}

int main()
{
    Money a(1, 5);
    Money b(0, 95);
    std::cout << a << " + " << b << " = " << a + b << '\n';

    std::ifstream in("racun.txt");
    if (!in) {
        std::cout << "Datoteka racun.txt ne postoji\n";
        return 1;
    }

    std::string item;
    Money price;
    Money total;
    Money max_price;
    std::string max_item;
    int count = 0;
    while (in >> item >> price) {
        total += price;
        if (max_price < price) {
            max_price = price;
            max_item = item;
        }
        ++count;
    }
    if (!in.eof())
        std::cout << "Neispravan zapis: " << item << '\n';

    std::cout << "Stavki: " << count << '\n';
    std::cout << "Ukupno: " << total << '\n';
    std::cout << "Najskuplje: " << max_item << ' ' << max_price << '\n';
    return 0;
}

/*
Ocekivani ispis:

    1.05 EUR + 0.95 EUR = 2.00 EUR
    Neispravan zapis: Sok
    Stavki: 5
    Ukupno: 17.23 EUR
    Najskuplje: Kava 7.99 EUR
*/
