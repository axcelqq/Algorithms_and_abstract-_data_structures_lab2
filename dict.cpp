#include "dict.h"

static size_t getHash(const std::string& str) {
    size_t hash = 5381;
    for (char c : str) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % DICT_SIZE;
}

static std::string toLower(const std::string& s) {
    std::string res = s;
    for (char& c : res) {
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
    }
    return res;
}

static int countUppercase(const std::string& s) {
    int count = 0;
    for (char c : s) {
        if (c >= 'A' && c <= 'Z') count++;
    }
    return count;
}

void initDict(Dictionary& d) {
    d.buckets = new DictNode*[DICT_SIZE]; // Выделяем память в куче
    for (int i = 0; i < DICT_SIZE; ++i) {
        d.buckets[i] = nullptr;
    }
}

void addToDict(Dictionary& d, const std::string& word) {
    std::string lw = toLower(word);
    size_t idx = getHash(lw);
    DictNode* n = new DictNode{lw, word, d.buckets[idx]};
    d.buckets[idx] = n;
}

int checkWord(const Dictionary& d, const std::string& word) {
    std::string lw = toLower(word);
    size_t idx = getHash(lw);
    DictNode* cur = d.buckets[idx];
    bool foundInDict = false;
    
    while (cur) {
        if (cur->lowerWord == lw) {
            foundInDict = true;
            if (cur->exactWord == word) return 0; // точное совпадение
        }
        cur = cur->next;
    }
    
    if (foundInDict) return 1; // в словаре есть, но ударение не совпало
    
    if (countUppercase(word) == 1) return 0;
    return 1;
}

void destroyDict(Dictionary& d) {
    for (int i = 0; i < DICT_SIZE; ++i) {
        DictNode* cur = d.buckets[i];
        while (cur) {
            DictNode* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
    }
    delete[] d.buckets;
}