#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <iostream>

class bigint
{
    private :
        std::string nbr;
        void norm();
        int comp(const bigint &x) const;
    public :
        bigint();
        bigint(int s);
        bigint(std::string str);
        bigint operator+(const bigint &x) const;
        bigint& operator+=(const bigint &x);
        bigint operator<<(int s);
        bigint operator>>(int s);
        bigint& operator>>=(int s);
        bigint& operator<<=(int s);
        int operator!=(const bigint &x) const;
        int operator==(const bigint &x) const;
        int operator>(const bigint &x) const;
        int operator<(const bigint &x) const;
        int operator>=(const bigint &x) const;
        int operator<=(const bigint &x) const;
        bigint operator++(int);
        bigint& operator++();
        std::string get() const;
};

std::ostream& operator<<(std::ostream &os, const bigint &x);

#endif