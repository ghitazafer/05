#include "bigint.hpp"

bigint& bigint::operator+=(const bigint& other)
{
    int carry = 0;
    int i = big.size() - 1;
    int j = other.big.size() - 1;

    std::string result;
    while (i >= 0 || j >= 0 || carry)
    {
        int x;
        if (i >= 0)
            x = big[i] - '0';
        else
            x = 0;
        int y;
        if (j >= 0)
            y = other.big[j] - '0';
        else
            y = 0;
        int sum = x + y + carry;
        carry = sum / 10;
        result.push_back((sum % 10) + '0');
        --i;
        --j;
    }
    std::reverse(result.begin(), result.end());
    big = result;
    return *this;
}

bigint bigint::operator+(const bigint& other)  const
{
    bigint result(*this);
    result += other;
    return result;
}

bigint& bigint::operator++()
{
    bigint one(1);
    *this += one;
    return *this;
}

bigint bigint::operator++(int)
{
    bigint old(*this);
    bigint one(1);
    *this += one;
    return old;
}

 bigint& bigint::operator<<=(unsigned int amount)
 {
    if(big != "0")
    {
        big.append(amount, '0');
    }
    return *this;
 }

 bigint& bigint::operator>>=(unsigned int amount)
 {
    if (big.size() >= amount)
        big.erase(big.size() - amount);
    else
        big = "0";
    return *this;
 }

 bigint bigint::operator<<(unsigned int amount) const
 {
    bigint copy(*this);
    copy <<= amount;
    return copy;
 }

 bigint bigint::operator>>(unsigned int amount) const
 {
    bigint copy(*this);
    copy >>= amount;
    return copy;
 }

bigint bigint::operator<<(const bigint& other) const
{
    unsigned int amount = std::atol(other.big.c_str());
    return (*this << amount);
}

bigint bigint::operator>>(const bigint& other) const
{
    unsigned int amount = std::atol(other.big.c_str());
    return (*this >> amount);
}

bigint& bigint::operator<<=(const bigint& other)
{
    unsigned int amount = std::atol(other.big.c_str());
    return (*this <<= amount);
}

bigint& bigint::operator>>=(const bigint& other)
{
    unsigned int amount = std::atol(other.big.c_str());
    return (*this >>= amount);
}

bool bigint::operator>(const bigint& other) const
{
    if (big.size() > other.big.size())
        return true;
    else if (big.size() < other.big.size())
        return false;
    else if (big > other.big)
        return true;
    return false;
}

bool bigint::operator<(const bigint& other) const
{
    return (!(*this > other));
}

bool bigint::operator>=(const bigint& other) const
{
    if (big == other.big)
        return true;
    else
        return (*this > other);
}

bool bigint::operator<=(const bigint& other) const
{
    if (big == other.big)
        return true;
    else
        return (*this < other);
}

bool bigint::operator==(const bigint& other) const
{
    if (big == other.big)
        return true;
    else
        return false;
}

bool bigint::operator!=(const bigint& other) const
{
    return (!(*this == other));
}

std::ostream& operator<<(std::ostream& out, const bigint& other)
{
    out << other.getBig();
    return out;
}