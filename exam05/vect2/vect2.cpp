#include "vect2.hpp"

// Constructeurs
vect2::vect2() : x(0), y(0) {}
vect2::vect2(int x, int y) : x(x), y(y) {}
vect2::vect2(const vect2& v) : x(v.x), y(v.y) {}

// Assignation
vect2& vect2::operator=(const vect2& v)
{
    if (this != &v) {
        x = v.x;
        y = v.y;
    }
    return *this;
}

// Accès []
int& vect2::operator[](int i) { return i ? y : x; }
int vect2::operator[](int i) const { return i ? y : x; }

// Opérateurs composés (modifient et retournent *this)
vect2& vect2::operator+=(const vect2& v) { x += v.x; y += v.y; return *this; }
vect2& vect2::operator-=(const vect2& v) { x -= v.x; y -= v.y; return *this; }
vect2& vect2::operator*=(const vect2& v) { x *= v.x; y *= v.y; return *this; }
vect2& vect2::operator*=(int n) { x *= n; y *= n; return *this; }

// Opérateurs binaires (créent copie puis utilisent composé)
vect2 vect2::operator+(const vect2& v) const { return vect2(*this) += v; }
vect2 vect2::operator-(const vect2& v) const { return vect2(*this) -= v; }
vect2 vect2::operator*(const vect2& v) const { return vect2(*this) *= v; }
vect2 vect2::operator*(int n) const { return vect2(*this) *= n; }
vect2 vect2::operator-() const { return vect2 (*this) *= -1; }

// Incrémentation/Décrémentation (pré: modifie et retourne *this, post: copie puis modifie)
vect2& vect2::operator++() { ++x; ++y; return *this; }
vect2& vect2::operator--() { --x; --y; return *this; }
vect2 vect2::operator++(int) { vect2 t(*this); x++; y++; return t; }
vect2 vect2::operator--(int) { vect2 t(*this); x--; y--; return t; }

// Comparaison
bool vect2::operator==(const vect2& v) const { return x == v.x && y == v.y; }
bool vect2::operator!=(const vect2& v) const { return x != v.x || y != v.y;}

// Destructeur
vect2::~vect2() {}

// Fonctions non-membres
vect2 operator*(int n, const vect2& v) { return v * n; }
std::ostream& operator<<(std::ostream& os, const vect2& v) { return os << "{" << v[0] << ", " << v[1] << "}"; }