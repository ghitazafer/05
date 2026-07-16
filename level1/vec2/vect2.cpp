#include "vect2.hpp"

vect2::vect2() : x(0), y(0) {}

vect2::vect2(int a, int b) : x(a), y(b) {}

vect2 vect2::operator+(const vect2& src) const
{
    return vect2(x + src.x, y + src.y);
}

vect2 vect2::operator-(const vect2& src) const
{
    return vect2(x - src.x, y - src.y);
}

vect2 vect2::operator*(int s) const
{
    return vect2(x * s, y * s);
}

vect2& vect2::operator+=(const vect2 &src)
{
    x += src.x;
    y += src.y;
    return *this;
}

vect2& vect2::operator-=(const vect2 &src)
{
    x -= src.x;
    y -= src.y;
    return *this;
}

vect2& vect2::operator*=(int s)
{
    x *= s;
    y *= s;
    return *this;
}

vect2 vect2::operator-() const
{
    return vect2(-x, -y);
}

vect2 vect2::operator++(int)
{
    vect2 old(x,y);
    x++;
    y++;
    return old;
}

vect2& vect2::operator++()
{
    x++;
    y++;
    return *this;
}

vect2 vect2::operator--(int)
{
    vect2 old(x,y);
    x--;
    y--;
    return old;
}

vect2& vect2::operator--()
{
    x--;
    y--;
    return *this;
}

int vect2::operator[](int s) const
{
    if (s == 0)
        return x;
    if (s == 1)
        return y;
    throw std::out_of_range("vect2 index");
}

int& vect2::operator[](int s)
{
    if (s == 0)
        return x;
    if (s == 1)
        return y;
    throw std::out_of_range("vect2 index");
}

bool vect2::operator!=(const vect2 &src) const
{
    return !(*this == src);
}

bool vect2::operator==(const vect2 &src) const
{
    if (x == src.x && y == src.y)
        return true;
    return false;
}

vect2 operator*(int s, const vect2 &a)
{
    vect2 copy(a);
    copy *= s;
    return (copy);
}

std::ostream& operator<<(std::ostream &os, const vect2 &s)
{
    os << "{" << s[0] << " ," << s[1] << "}";
    return os;
}