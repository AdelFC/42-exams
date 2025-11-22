#include "bigint.hpp"

// Retire les zéros non significatifs
void bigint::removeLeadingZeros()
{
    size_t pos = 0;
    while (pos < digits.length() - 1 && digits[pos] == '0')
        pos++;
    digits = digits.substr(pos);
}

// Constructeurs
bigint::bigint() : digits("0") {}
bigint::bigint(const bigint& b) : digits(b.digits) {}
bigint::bigint(unsigned long long n)
{
    if (n == 0)
        digits = "0";
    else
    {
        digits = "";
        while (n > 0)
        {
            digits = char('0' + (n % 10)) + digits;
            n /= 10;
        }
    }
}

// Assignation
bigint& bigint::operator=(const bigint& b)
{
    if (this != &b)
        digits = b.digits;
    return *this;
}

// Destructeur
bigint::~bigint() {}

// Opérateurs composés (modifient et retournent *this)
bigint& bigint::operator+=(const bigint& b)
{
    std::string result = "";
    int carry = 0;
    int i = digits.length() - 1;
    int j = b.digits.length() - 1;

    while (i >= 0 || j >= 0 || carry)
    {
        int sum = carry;
        if (i >= 0)
            sum += digits[i--] - '0';
        if (j >= 0)
            sum += b.digits[j--] - '0';
        result = char('0' + (sum % 10)) + result;
        carry = sum / 10;
    }

    digits = result;
    removeLeadingZeros();
    return *this;
}

bigint& bigint::operator<<=(const bigint& b)
{
    // Convertir b en unsigned long long pour le nombre de décalages
    unsigned long long shifts = 0;
    for (size_t i = 0; i < b.digits.length(); i++)
        shifts = shifts * 10 + (b.digits[i] - '0');

    // Ajouter 'shifts' zéros à la fin
    for (unsigned long long i = 0; i < shifts; i++)
        digits += '0';

    removeLeadingZeros();
    return *this;
}

bigint& bigint::operator>>=(const bigint& b)
{
    // Convertir b en unsigned long long pour le nombre de décalages
    unsigned long long shifts = 0;
    for (size_t i = 0; i < b.digits.length(); i++)
        shifts = shifts * 10 + (b.digits[i] - '0');

    // Retirer 'shifts' chiffres de la fin
    if (shifts >= digits.length())
        digits = "0";
    else
        digits = digits.substr(0, digits.length() - shifts);

    removeLeadingZeros();
    return *this;
}

// Opérateurs binaires (créent copie puis utilisent composé)
bigint bigint::operator+(const bigint& b) const { return bigint(*this) += b; }
bigint bigint::operator<<(const bigint& b) const { return bigint(*this) <<= b; }
bigint bigint::operator>>(const bigint& b) const { return bigint(*this) >>= b; }

// Incrémentation (pré: modifie et retourne *this, post: copie puis modifie)
bigint& bigint::operator++() { *this += bigint(1); return *this; }
bigint bigint::operator++(int) { bigint temp(*this); ++*this; return temp; }

// Comparaison
bool bigint::operator==(const bigint& b) const { return digits == b.digits; }
bool bigint::operator!=(const bigint& b) const { return digits != b.digits; }
bool bigint::operator<(const bigint& b) const
{
    if (digits.length() != b.digits.length())
        return digits.length() < b.digits.length();
    return digits < b.digits;
}
bool bigint::operator<=(const bigint& b) const { return *this < b || *this == b; }
bool bigint::operator>(const bigint& b) const { return !(*this <= b); }
bool bigint::operator>=(const bigint& b) const { return !(*this < b); }

// Fonctions non-membres
std::ostream& operator<<(std::ostream& os, const bigint& b) { return os << b.digits; }
