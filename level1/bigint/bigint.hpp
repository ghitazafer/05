#pragma once

#include <iostream>
#include <algorithm>

class bigint 
{
    private:
        std::string big;
    public:
        bigint(unsigned int n) : big(std::to_string(n)) {};
        bigint(const bigint& other) : big(other.big) {};
        bigint() : big("0") {};
        bigint& operator=(const bigint& other)
        {
            if (this != &other)
            {
                big = other.big;
            }
            return *this;
        };
        ~bigint() {};
        std::string getBig() const {return big;};

        bigint& operator+=(const bigint& other);
        bigint operator+(const bigint& other) const;

        bigint operator++(int);
        bigint& operator++();

        bigint operator<<(unsigned int amount) const;
        bigint operator>>(unsigned int amount) const;
        bigint& operator<<=(unsigned int amount);
        bigint& operator>>=(unsigned int amount);

        bigint operator<<(const bigint& other) const;
        bigint operator>>(const bigint& other) const;
        bigint& operator<<=(const bigint& other);
        bigint& operator>>=(const bigint& other);

        bool operator>(const bigint& other) const;
        bool operator<(const bigint& other) const;
        bool operator>=(const bigint& other) const;
        bool operator<=(const bigint& other) const;
        bool operator==(const bigint& other) const;
        bool operator!=(const bigint& other) const;
};

std::ostream& operator<<(std::ostream& out, const bigint& other);