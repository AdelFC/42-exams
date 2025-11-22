#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <iostream>
#include <string>

class bigint
{
private:
    std::string digits;
    void removeLeadingZeros();

public:
    bigint();
    bigint(unsigned long long n);
    bigint(const bigint& b);
    bigint& operator=(const bigint& b);
    ~bigint();

    bigint& operator+=(const bigint& b);
    bigint& operator<<=(const bigint& b);
    bigint& operator>>=(const bigint& b);

    bigint operator+(const bigint& b) const;
    bigint operator<<(const bigint& b) const;
    bigint operator>>(const bigint& b) const;

    bigint& operator++();
    bigint operator++(int);

    bool operator<(const bigint& b) const;
    bool operator<=(const bigint& b) const;
    bool operator>(const bigint& b) const;
    bool operator>=(const bigint& b) const;
    bool operator==(const bigint& b) const;
    bool operator!=(const bigint& b) const;

    friend std::ostream& operator<<(std::ostream& os, const bigint& b);
};

std::ostream& operator<<(std::ostream& os, const bigint& b);

#endif
