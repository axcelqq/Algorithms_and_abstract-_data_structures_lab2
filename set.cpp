#include "set.h"

void initSet(Set& s) {
    initTable(s.ht, 10007, 1);
}

void setAdd(Set& s, const std::string& val) {
    insert(s.ht, val);
}

void setDel(Set& s, const std::string& val) {
    removeKey(s.ht, val);
}

bool setAt(const Set& s, const std::string& val) {
    return search(s.ht, val);
}

void destroySet(Set& s) {
    destroyTable(s.ht);
}