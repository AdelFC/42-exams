#include "set.hpp"

set::set(searchable_bag& b): bag(&b) {}
set::set(const set& src): bag(src.bag) {}
set& set::operator=(const set& src)
{
    if (this != &src)
    {
        bag = src.bag;
    }
    return *this;
}
set::~set() {}

void set::insert(int value) { if (!bag->has(value)) bag->insert(value); }
void set::insert(int* values, int count) { for (int i = 0; i < count; i++) insert(values[i]); }
void set::print() const { bag->print();}
void set::clear() { bag->clear();}
bool set::has(int value) const { return bag->has(value);}
searchable_bag& set::get_bag() const { return *bag; }
