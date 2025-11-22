#ifndef SET_HPP
#define SET_HPP

#include "searchable_bag.hpp"

class set
{
private :
    searchable_bag* bag;
public :
    set(searchable_bag& b);
    set(const set& src);
    set& operator=(const set& src);
    ~set();

	bool has(int value) const;

    void insert(int value);
    void insert(int* values, int count);
    void print() const;
    void clear();
    searchable_bag& get_bag() const;
};

#endif