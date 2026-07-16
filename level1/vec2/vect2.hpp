# pragma once

#include <iostream>

class vect2
{
    private:
        int x;
        int y;
    public:
        vect2();
        vect2(int a, int b);

        vect2 operator+(const vect2& src) const;
        vect2 operator-(const vect2& src) const;
        vect2 operator*(int src) const;
        vect2 operator-() const;

        vect2& operator+=(const vect2& src);
        vect2& operator-=(const vect2& src);
        vect2& operator*=(int src);

        vect2& operator++();
        vect2 operator++(int);
        vect2& operator--();
        vect2 operator--(int);

        int operator[](int s) const;
        int& operator[](int s);

        bool operator==(const vect2& src) const;
        bool operator!=(const vect2& src) const;
};

vect2 operator*(int s, const vect2& src);
std::ostream& operator<<(std::ostream& os, const vect2& s);