// Vjezba 8, zadatak 5: napisite klase Account, SavingsAccount i CurrentAccount iznad funkcija.

#include <iostream>
#include <string>
#include <vector>

// ovdje napisite klase
class Account
{
    std::string vlasnik;
    double stanje;

protected:
    void change(double amount)
    {
        stanje += amount;
    }

    double balance() const
    {
        return stanje;
    }

public:
    Account(const std::string& vlasnik, double stanje)
        : vlasnik(vlasnik), stanje(stanje) {}

    virtual ~Account() = default;

    virtual bool withdraw(double amount)
    {
        if (amount < 0 || stanje < amount)
            return false;

        change(-amount);
        return true;
    }

    virtual void month_end() {}

    void print() const
    {
        std::cout << vlasnik << ": " << stanje << '\n';
    }
};

class SavingsAccount : public Account
{
    double stopa;

public:
    SavingsAccount(const std::string& vlasnik, double stanje, double stopa)
        : Account(vlasnik, stanje), stopa(stopa) {}

    void month_end() override
    {
        change(balance() * stopa);
    }
};

class CurrentAccount : public Account
{
    double limit;

public:
    CurrentAccount(const std::string& vlasnik, double stanje, double limit)
        : Account(vlasnik, stanje), limit(limit) {}

    bool withdraw(double amount) override
    {
        if (amount < 0 || balance() - amount < -limit)
            return false;

        change(-amount);
        return true;
    }
};

void end_by_value(Account a) { a.month_end(); }
void end_by_ref(Account& a) { a.month_end(); }

int main()
{
    // SavingsAccount: vlasnik, pocetno stanje, kamatna stopa
    SavingsAccount ana("Ana", 1000, 0.01);
    // CurrentAccount: vlasnik, pocetno stanje, dopusteni minus
    CurrentAccount marko("Marko", 100, 500);

    std::vector<Account*> accounts = {&ana, &marko};

    for (Account* a : accounts)
        std::cout << a->withdraw(300) << ' ';
    std::cout << '\n';
    for (Account* a : accounts)
        a->print();

    end_by_value(ana);
    ana.print();
    end_by_ref(ana);
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    1 1
    Ana: 700
    Marko: -200
    Ana: 700
    Ana: 707
*/
