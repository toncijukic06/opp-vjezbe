// Vjezba 7, zadatak 1: napisite strukturu Vec2 i operatore iznad main.

#include <iostream>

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

int main()
{
    Vec2 player{2, 3};
    Vec2 right{1, 0};
    Vec2 down{0, 1};

    player += right;
    std::cout << player << '\n';

    player += 2 * down;
    std::cout << player << '\n';

    Vec2 target = player + right * 3 - down;
    std::cout << target << '\n';

    Vec2 enemy{6, 4};
    std::cout << (target == enemy) << ' ' << (player != enemy) << '\n';

    std::cout << player << " -> " << target << '\n';

    return 0;
}

/*
Ocekivani ispis:

    (3, 3)
    (3, 5)
    (6, 4)
    1 1
    (3, 5) -> (6, 4)
*/
