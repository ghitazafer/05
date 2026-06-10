#ifndef VECT_HPP
#define VECT_HPP

#include <iostream>

class vect2
{
    private :
        int x;
        int y;
    public :
        vect2();
        vect2(int a, int b);
        vect2 operator+(const vect2 &s) const;
        vect2 operator-(const vect2 &s) const;
        vect2 operator*(int s) const;

        vect2& operator+=(const vect2 &s);
        vect2& operator-=(const vect2 &s);
        vect2& operator*=(int s);
        vect2 operator-() const;

        vect2 operator++(int);
        vect2& operator++();
        vect2 operator--(int);
        vect2& operator--();

        int operator[](int s) const;
        int& operator[](int s);

        bool operator!=(const vect2 &s);
        bool operator==(const vect2 &s);
};

std::ostream& operator<<(std::ostream &os, const vect2 &s);
vect2 operator*(int s, const vect2 &a);

#endif