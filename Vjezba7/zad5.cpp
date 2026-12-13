// Vjezba 7, zadatak 5: kopirajte Vec2 iz zadatka 1 i napisite klasu InRange.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// ovdje kopirajte Vec2 i operatore iz zadatka 1
struct Vec2
{
    int x;
    int y;

    Vec2& operator+=(const Vec2& r)
    {
        x += r.x;
        y += r.y;
        return *this;
    }

    Vec2& operator-=(const Vec2& r)
    {
        x -= r.x;
        y -= r.y;
        return *this;
    }

    Vec2& operator*=(int s)
    {
        x *= s;
        y *= s;
        return *this;
    }
};

Vec2 operator+(Vec2 l, Vec2 r)
{
    l += r;
    return l;
}

Vec2 operator-(Vec2 l, Vec2 r)
{
    l -= r;
    return l;
}

Vec2 operator*(Vec2 l, int s)
{
    l *= s;
    return l;
}

Vec2 operator*(int s, Vec2 r)
{
    r *= s;
    return r;
}

bool operator==(const Vec2& l, const Vec2& r)
{
    return l.x == r.x && l.y == r.y;
}

bool operator!=(const Vec2& l, const Vec2& r)
{
    return !(l == r);
}

std::ostream& operator<<(std::ostream& os, const Vec2& v)
{
    os << "(" << v.x << ", " << v.y << ")";
    return os;
}

// ovdje napisite struct Enemy
struct Enemy
{
    std::string name;
    Vec2 position;
};

// ovdje napisite klasu InRange
class InRange
{
    Vec2 center;
    int range;

public:
    InRange(Vec2 c, int r) : center(c), range(r) {}

    bool operator()(const Enemy& enemy) const
    {
        int dx = enemy.position.x - center.x;
        int dy = enemy.position.y - center.y;
        return dx * dx + dy * dy <= range * range;
    }
};

int main()
{
    std::vector<Enemy> enemies = {
        {"Goblin", {2, 2}}, {"Troll", {6, 1}}, {"Bat", {3, 5}},
        {"Ghost", {0, 0}}, {"Slime", {7, 7}}
    };
    Vec2 player{3, 3};

    InRange near(player, 2);                                           // konstruktor, 2 je domet
    std::cout << near(enemies[0]) << ' ' << near(enemies[1]) << '\n';  // operator()

    /* ovdje pozovite count_if s funkcijskim objektom */
    std::cout << std::count_if(enemies.begin(), enemies.end(), near) << '\n';

    int range = 2;

    /* ovdje pozovite count_if s lambdom */
    std::cout << std::count_if(enemies.begin(), enemies.end(),
        [player, range](const Enemy& enemy) {
            int dx = enemy.position.x - player.x;
            int dy = enemy.position.y - player.y;
            return dx * dx + dy * dy <= range * range;
        }) << '\n';
    return 0;
}

/*
Ocekivani ispis:

    1 0
    2
    2
*/
