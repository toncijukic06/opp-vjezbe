#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Enemy
{
protected:
    std::string naziv;
    int zdravlje;

public:
    Enemy(const std::string &n, int h) : naziv(n), zdravlje(h) {}

    std::string get_naziv() const { return naziv; }
    int get_zdravlje() const { return zdravlje; }

    virtual void take_damage(int d)
    {
        if (zdravlje - d < 0)
        {
            zdravlje = 0;
        }
        else
        {
            zdravlje -= d;
        }
    }

    virtual ~Enemy()
    {
        std::cout << naziv << " nestaje\n";
    }
};

class Goblin : public Enemy
{
public:
    Goblin(const std::string &n = "Goblin") : Enemy(n, 20) {}
};

class Bat : public Enemy
{
    int brojac = 0;
public:
    Bat(const std::string &n = "Bat") : Enemy(n, 15) {}

    void take_damage(int d) override
    {
        brojac = (brojac + 1) % 2;
        if (brojac) {
            Enemy::take_damage(d);
        } else {
            std::cout << "Bat izbjegne udarac\n";
        }
    }
};

class Ghost : public Enemy
{
public:
    Ghost(const std::string &n = "Ghost") : Enemy(n, 30) {}

    void take_damage(int d) override
    {
        Enemy::take_damage(d / 2);
    }
};

std::unique_ptr<Enemy> spawn(const std::string &type)
{
    if (type == "goblin")
    {
        return std::make_unique<Goblin>();
    }
    if (type == "bat")
    {
        return std::make_unique<Bat>();
    }
    if (type == "ghost")
    {
        return std::make_unique<Ghost>();
    }
    throw std::invalid_argument("nepoznat neprijatelj: " + type);
}

class Level
{
    std::vector<std::unique_ptr<Enemy>> enemies;

public:
    Level() = default;

    Level(const Level &) = delete;
    Level &operator=(const Level &) = delete;

    void add(std::unique_ptr<Enemy> e)
    {
        enemies.push_back(std::move(e));
    }

    std::size_t size() const
    {
        return enemies.size();
    }

    void print() const
    {
        for (const auto &ptr : enemies)
        {
            std::cout << ptr->get_naziv() << ' ' << ptr->get_zdravlje() << '\n';
        }
    }

    void explode(int d)
    {
        for (const auto &ptr : enemies)
        {
            ptr->take_damage(d);
        }

        for (auto it = enemies.begin(); it != enemies.end(); )
        {
            if ((*it)->get_zdravlje() == 0)
            {
                it = enemies.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

int main() {
    Level level;
    level.add(spawn("goblin"));
    level.add(spawn("bat"));

    auto ghost = spawn("ghost");
    level.add(std::move(ghost));
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    std::cout << "--- bomba 12\n";
    level.explode(12);
    level.print();

    try {
        level.add(spawn("dragon"));
    }
    catch (const std::invalid_argument& e) {
        std::cout << e.what() << '\n';
    }


    std::cout << "--- kraj\n";
}