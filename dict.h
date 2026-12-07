#ifndef DICT_H
#define DICT_H

#include <string>

const int DICT_SIZE = 100003;

struct DictNode {
    std::string lowerWord; 
    std::string exactWord; 
    DictNode* next;
};

struct Dictionary {
    DictNode** buckets; // Указатель на массив указателей
};

void initDict(Dictionary& d);
void addToDict(Dictionary& d, const std::string& word);
int checkWord(const Dictionary& d, const std::string& word);
void destroyDict(Dictionary& d);

#endif