#ifndef SET_H
#define SET_H

#include "hash_table.h"
#include <string>

struct Set {
    HashTable ht;
};

void initSet(Set& s);
void setAdd(Set& s, const std::string& val);
void setDel(Set& s, const std::string& val);
bool setAt(const Set& s, const std::string& val);
void destroySet(Set& s);

#endif