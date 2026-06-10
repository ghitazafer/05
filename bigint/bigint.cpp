#include "bigint.hpp"

bigint::bigint() : nbr("0") {}

bigint::bigint(int s)
{
    if (s == 0)
    {
        nbr = "0";
        return ;
    }
    nbr = "";
    while (s > 0)
    {
        nbr.insert(nbr.begin(), (s % 10) + 48);
        s /= 10;
    }
}

bigint::bigint(std::string str) : nbr(str)
{
    norm();
}
void bigint::norm() 
{
    size_t p = nbr.find_first_not_of("0");
    if (p == std::string::npos)
        nbr = "0";
    else
        nbr = nbr.substr(p);
}

int bigint::comp(const bigint &x) const
{
    if (nbr.size() > x.nbr.size())
        return 1;
    if (nbr.size() < x.nbr.size())
        return -1;
    if (nbr > x.nbr)
        return 1;
    if (nbr < x.nbr)
        return -1;
    return 0;
}

bigint bigint::operator+(const bigint &x) const
{
    int i = nbr.size() - 1;
    int j = x.nbr.size() - 1;
    int c = 0;
    std::string res = "";
    while ( i >= 0 || j >= 0 || c)
    {
        int a = 0 ,b= 0;
        if (i >= 0)
            a = nbr[i] - 48;
        if (j >= 0)
            b = x.nbr[j] - 48;
        int s = a + b + c;
        c = s / 10;
        res.insert(res.begin() , (s % 10) + 48);
        i--,j--;
    }
    return bigint(res);
}

bigint& bigint::operator+=(const bigint &x)
{
    *this = *this + x;
    return *this;
}

bigint bigint::operator<<(int s)
{
    if (s == 0)
        return *this;
    return bigint(nbr + std::string(s, '0'));
}

bigint bigint::operator>>(int s)
{
    if ((size_t)s >= nbr.size())
        return (bigint("0"));
    return bigint(nbr.substr(0, nbr.size() - s));
}

bigint& bigint::operator<<=(int s)
{
    *this = *this << s;
    return *this;
}

bigint& bigint::operator>>=(int s)
{
    *this = *this >> s;
    return *this;
}

int bigint::operator!=(const bigint &x) const
{
    return comp(x) != 0;
}

int bigint::operator==(const bigint &x) const
{
    return comp(x) == 0;
}

int bigint::operator>=(const bigint &x) const
{
    return comp(x) >= 0;
}

int bigint::operator<=(const bigint &x) const
{
    return comp(x) <= 0;
}

int bigint::operator<(const bigint &x) const
{
    return comp(x) < 0;
}

int bigint::operator>(const bigint &x) const
{
    return comp(x) > 0;
}

bigint bigint::operator++(int)
{
    bigint old(nbr);
    *this = *this + bigint(1);
    return (old);
}

bigint& bigint::operator++()
{
    *this = *this + bigint(1);
    return *this;
}

std::string bigint::get() const
{
    return nbr;
}

std::ostream& operator<<(std::ostream &os, const bigint &x)
{
    os << x.get();
    return os;
}