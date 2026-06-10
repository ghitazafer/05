#include "vect.hpp"

vect2::vect2() : x(0), y(0) {}

vect2::vect2(int a, int b) : x(a), y(b) {}

vect2 vect2::operator+(const vect2 &s) const
{
    return vect2(x + s.x, y + s.y);
}

vect2 vect2::operator-(const vect2 &s) const
{
    return vect2(x - s.x, y - s.y);
}

vect2 vect2::operator*(int s) const
{
    return vect2(x * s, y * s);
}

vect2& vect2::operator+=(const vect2 &s)
{
    x += s.x;
    y += s.y;
    return *this;
}

vect2& vect2::operator-=(const vect2 &s)
{
    x -= s.x;
    y -= s.y;
    return *this;
}

vect2 vect2::operator-() const
{
    return vect2(-x, -y);
}

vect2& vect2::operator*=(int s)
{
    x *= s;
    y *= s;
    return *this;
}

vect2 vect2::operator++(int)
{
    vect2 old(x, y);
    x++,y++;
    return old;
}

vect2& vect2::operator++()
{
    x++,y++;
    return *this;
}

vect2 vect2::operator--(int)
{
    vect2 old(x, y);
    x--,y--;
    return old;
}

vect2& vect2::operator--()
{
    x--,y--;
    return *this;
}

int vect2::operator[](int s) const
{
    if (s == 0)
        return x;
    return y;
}

int& vect2::operator[](int s)
{
    if (s == 0)
        return x;
    return y;
}

bool vect2::operator==(const vect2 &s)
{
    return (x == s.x && y == s.y);
}

bool vect2::operator!=(const vect2 &s)
{
    return !(*this == s);
}

vect2 operator*(int s, const vect2 &a)
{
    return vect2(a[0] * s, a[1] * s);
}

std::ostream& operator<<(std::ostream &os, const vect2 &s)
{
    os << "{" << s[0] << " ," << s[1] << "}";
    return os;
}
